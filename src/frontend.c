#include <frontend.h>
#include <formats.h>
#include <SDL3_image/SDL_image.h>
#include <stdlib.h>

static bool frontend_init(Frontend *ui)
{
    if (!SDL_Init(SDL_INIT_VIDEO)) return false;
    if (!TTF_Init()) return false;

    if (!SDL_CreateWindowAndRenderer("Media Downloader", WIDTH, HEIGHT,
        SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY, &ui->window, &ui->graphics.renderer))
    {
        return false;
    }

    SDL_SetWindowMinimumSize(ui->window, 720, 540);
    if (!SDL_SetRenderLogicalPresentation(ui->graphics.renderer, WIDTH, HEIGHT, SDL_LOGICAL_PRESENTATION_LETTERBOX))
    {
        return false;
    }

    const char *base = SDL_GetBasePath();
    if (!base) return false;

    char *path = NULL;
    if (SDL_asprintf(&path, "%sassets/Images/logo.png", base) < 0) return false;
    ui->logo = IMG_LoadTexture(ui->graphics.renderer, path);
    SDL_free(path);
    if (!ui->logo) return false;

    if (SDL_asprintf(&path, "%sassets/Fonts/Inter_18pt-SemiBold.ttf", base) < 0) return false;
    ui->graphics.font = TTF_OpenFont(path, 15);
    SDL_free(path);
    if (!ui->graphics.font) return false;

    const char *folder = SDL_GetUserFolder(SDL_FOLDER_DOWNLOADS);
    ui->folder = SDL_strdup(folder ? folder : ".");
    return ui->folder != NULL;
}

static bool render_frame(Frontend *ui)
{
    SDL_FRect presentation;
    if (!SDL_GetRenderLogicalPresentationRect(ui->graphics.renderer, &presentation)) return false;

    float scale = presentation.w / WIDTH;
    if (scale > 0.0f && scale != ui->graphics.scale)
    {
        if (!TTF_SetFontSize(ui->graphics.font, 15.0f * scale)) return false;
        ui->graphics.scale = scale;
    }

    frontend_form(ui, NULL);
    return SDL_RenderPresent(ui->graphics.renderer);
}

static void frontend_destroy(Frontend *ui)
{
    SDL_free(ui->folder);
    SDL_DestroyProcess(ui->process);
    widget_renderer_destroy(&ui->graphics);

    TTF_CloseFont(ui->graphics.font);
    SDL_DestroyTexture(ui->logo);
    SDL_DestroyRenderer(ui->graphics.renderer);
    SDL_DestroyWindow(ui->window);
    if (TTF_WasInit()) TTF_Quit();
    SDL_Quit();
}

int frontend_run(void)
{
    Frontend ui =
    {
        .graphics.scale = 1.0f,
        .audio_quality = 1,
        .video_quality = VIDEO_QUALITIES_COUNT - 1
    };

    if (!frontend_init(&ui))
    {
        SDL_Log("Error initializing frontend: %s", SDL_GetError());
        frontend_destroy(&ui);
        return EXIT_FAILURE;
    }

    SDL_Event event;
    bool redraw = true;
    int result = EXIT_SUCCESS;

    while (!ui.quit || ui.choosing)
    {
        if (redraw && !render_frame(&ui))
        {
            SDL_Log("Error rendering frontend: %s", SDL_GetError());
            result = EXIT_FAILURE;
            break;
        }

        redraw = false;
        if (SDL_WaitEventTimeout(&event, ui.process ? 150 : -1))
        {
            do
            {
                if (frontend_event(&ui, &event)) redraw = true;
            } while (SDL_PollEvent(&event));
        }

        if (update_download(&ui)) redraw = true;
    }

    frontend_destroy(&ui);
    return result;
}
