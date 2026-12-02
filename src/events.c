#include <frontend.h>
#include <string.h>

static void SDLCALL folder_selected(void *userdata, const char *const *files, int filter)
{
    (void) userdata;
    (void) filter;
    SDL_Event event = { .type = SDL_EVENT_USER };
    event.user.code = files ? 0 : 1;
    if (files && files[0]) event.user.data1 = SDL_strdup(files[0]);
    if (!SDL_PushEvent(&event)) SDL_free(event.user.data1);
}

static void insert_text(Frontend *ui, const char *text)
{
    if (!text) return;
    size_t skip = strspn(text, " \t\r\n");
    size_t length = strcspn(text + skip, "\r\n\t ");
    if (!length) return;
    size_t used = ui->selected ? 0 : SDL_strlen(ui->url);
    if (length >= sizeof(ui->url) - used)
    {
        SDL_strlcpy(ui->status, "Link is too long.", sizeof(ui->status));
        return;
    }
    SDL_memcpy(ui->url + used, text + skip, length);
    ui->url[used + length] = '\0';
    ui->selected = false;
}

static void paste(Frontend *ui)
{
    char *text = SDL_GetClipboardText();
    insert_text(ui, text);
    SDL_free(text);
}

static void handle_key(Frontend *ui, const SDL_Event *event)
{
    SDL_Keycode key = event->key.key;
    bool shortcut = (event->key.mod & (SDL_KMOD_CTRL | SDL_KMOD_GUI)) != 0;
    if (shortcut && key == SDLK_A) ui->selected = true;
    if (shortcut && key == SDLK_V) paste(ui);
    if (key == SDLK_BACKSPACE || (key == SDLK_DELETE && ui->selected))
    {
        size_t end = SDL_strlen(ui->url);
        if (ui->selected) end = 0;
        else if (end)
        {
            --end;
            while (end && ((unsigned char) ui->url[end] & 0xC0) == 0x80) --end;
        }
        ui->url[end] = '\0';
        ui->selected = false;
    }
    if (key == SDLK_RETURN)
    {
        begin_download(ui);
    }
}

bool frontend_event(Frontend *ui, SDL_Event *event)
{
    switch (event->type)
    {
        case SDL_EVENT_QUIT:
            if (ui->process)
            {
                SDL_strlcpy(ui->status, "Download in progress. Close the window when it finishes.", sizeof(ui->status));
            }
            else
            {
                ui->quit = true;
            }
            return true;

        case SDL_EVENT_USER:
            ui->choosing = false;
            if (event->user.data1)
            {
                SDL_free(ui->folder);
                ui->folder = event->user.data1;
            }
            if (event->user.code)
            {
                SDL_strlcpy(ui->status, "Could not open the folder picker.", sizeof(ui->status));
            }
            return true;

        case SDL_EVENT_WINDOW_EXPOSED:
        case SDL_EVENT_WINDOW_RESIZED:
        case SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED:
        case SDL_EVENT_WINDOW_DISPLAY_SCALE_CHANGED:
        case SDL_EVENT_WINDOW_RESTORED:
            return true;

        default:
            break;
    }

    if (ui->process || ui->choosing || ui->quit) return false;

    if (event->type == SDL_EVENT_MOUSE_BUTTON_DOWN && event->button.button == SDL_BUTTON_LEFT)
    {
        if (!SDL_ConvertEventToRenderCoordinates(ui->graphics.renderer, event)) return false;

        SDL_FPoint point = { event->button.x, event->button.y };
        ui->editing = false;
        ui->selected = false;
        SDL_StopTextInput(ui->window);
        switch (frontend_form(ui, &point))
        {
            case action_edit:
                ui->editing = true;
                SDL_StartTextInput(ui->window);
                break;
            case action_paste:
                ui->selected = true;
                paste(ui);
                break;
            case action_download:
                begin_download(ui);
                break;
            case action_folder:
                ui->choosing = true;
                SDL_ShowOpenFolderDialog(folder_selected, NULL, ui->window, ui->folder, false);
                break;
            default:
                break;
        }
        return true;
    }

    if (ui->editing && event->type == SDL_EVENT_TEXT_INPUT)
    {
        insert_text(ui, event->text.text);
        return true;
    }

    if (ui->editing && event->type == SDL_EVENT_KEY_DOWN)
    {
        handle_key(ui, event);
        return true;
    }

    return false;
}
