#include <frontend.h>
#include <formats.h>

enum FormAction frontend_form(Frontend *ui, const SDL_FPoint *point)
{
    static const char *const modes[] = { "Audio", "Video", "Both" };
    static const char *const scopes[] = { "Single", "Playlist" };
    bool audio = ui->mode != save_video;
    bool video = ui->mode != save_audio;
    const char *format = AUDIO_FORMATS[ui->audio_format];
    bool lossless = SDL_strcmp(format, "flac") == 0 || SDL_strcmp(format, "wav") == 0;
    float video_y = audio ? 446.0f : 316.0f;

    Widget widgets[] =
    {
        { .type = wd_panel, .rect = {0, 0, WIDTH, 80}, .visible = true },
        { .type = wd_image, .rect = {32, 18, 36, 44}, .visible = true, .texture = ui->logo },
        { .type = wd_text, .rect = {80, 18, 260, 44}, .visible = true, .text = "Media Downloader" },

        { .type = wd_text, .rect = {180, 95, 600, 24}, .visible = true, .text = "Media link" },
        {
            .type = wd_input, .rect = {180, 124, 510, 42}, .visible = true, .id = action_edit,
            .text = *ui->url ? ui->url : "https://", .input = { ui->editing, ui->selected }
        },
        {
            .type = wd_button, .rect = {694, 124, 86, 42}, .visible = true,
            .text = "Paste", .id = action_paste
        },

        {
            .type = wd_choices, .rect = {180, 180, 600, 60}, .visible = true,
            .text = "Save as", .choices = { modes, SDL_arraysize(modes), &ui->mode }
        },
        {
            .type = wd_choices, .rect = {180, 248, 600, 60}, .visible = true,
            .text = "Download from link", .choices = { scopes, SDL_arraysize(scopes), &ui->playlist }
        },
        {
            .type = wd_choices, .rect = {180, 316, 600, 60}, .visible = audio,
            .text = "Audio format", .choices = { AUDIO_FORMATS, AUDIO_FORMATS_COUNT, &ui->audio_format }
        },
        {
            .type = wd_choices, .rect = {180, 381, 600, 60}, .visible = audio && !lossless,
            .text = "Audio quality", .choices = { AUDIO_QUALITIES, AUDIO_QUALITIES_COUNT, &ui->audio_quality }
        },
        { .type = wd_text, .rect = {180, 381, 600, 34}, .visible = audio && lossless, .text = "Lossless encoding" },
        {
            .type = wd_choices, .rect = {180, video_y, 600, 60}, .visible = video,
            .text = "Video format", .choices = { VIDEO_FORMATS, VIDEO_FORMATS_COUNT, &ui->video_format }
        },
        {
            .type = wd_choices, .rect = {180, video_y + 65, 600, 60}, .visible = video,
            .text = "Maximum video resolution", .choices = { VIDEO_QUALITIES, VIDEO_QUALITIES_COUNT, &ui->video_quality }
        },

        {
            .type = wd_button, .rect = {180, 582, 600, 46}, .visible = true, .active = true,
            .text = ui->process ? "Downloading..." : "Download", .id = action_download
        },
        { .type = wd_text, .rect = {180, 636, 494, 32}, .visible = true, .text = ui->folder },
        {
            .type = wd_button, .rect = {684, 636, 96, 32}, .visible = true,
            .text = "Change", .id = action_folder
        },
        { .type = wd_text, .rect = {180, 676, 600, 30}, .visible = true, .text = ui->status }
    };

    if (point)
    {
        for (size_t i = 0; i < SDL_arraysize(widgets); ++i)
        {
            if (widget_click(&widgets[i], *point)) return widgets[i].id;
        }
        return action_none;
    }

    ui->graphics.label_count = 0;
    SDL_SetRenderDrawColor(ui->graphics.renderer, HEXCOLOR(0x0F1115FF));
    SDL_RenderClear(ui->graphics.renderer);
    for (size_t i = 0; i < SDL_arraysize(widgets); ++i)
    {
        widget_render(&widgets[i], &ui->graphics);
    }
    return action_none;
}
