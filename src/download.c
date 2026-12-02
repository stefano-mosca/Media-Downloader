#include <download.h>
#include <frontend.h>
#include <formats.h>

SDL_Process *download_start(const Download *download)
{
    if (SDL_strncmp(download->url, "https://", 8) && SDL_strncmp(download->url, "http://", 7))
    {
        SDL_SetError("Enter an HTTP or HTTPS media link.");
        return NULL;
    }

    const char *playlist = download->playlist ? "--yes-playlist" : "--no-playlist";
    const char *filename = download->playlist ? "%(playlist_index)s - %(title)s.%(ext)s" : "%(title)s.%(ext)s";

    if (download->video)
    {
        int height = SDL_atoi(download->quality);
        char selector[128];
        SDL_snprintf(selector, sizeof(selector), "bv*[height<=%d]+ba/b[height<=%d]", height, height);

        const char *args[] =
        {
            "yt-dlp", "--ignore-config", playlist,
            "-P", download->folder,
            "-o", filename,
            "-f", selector,
            "--merge-output-format", "mkv",
            "--recode-video", download->format,
            "--", download->url,
            NULL
        };
        return SDL_CreateProcess(args, false);
    }

    const char *args[] =
    {
        "yt-dlp", "--ignore-config", playlist,
        "-P", download->folder,
        "-o", filename,
        "-f", "ba/b", "-x",
        "--audio-format", download->format,
        "--audio-quality", download->quality,
        "--", download->url,
        NULL
    };
    return SDL_CreateProcess(args, false);
}

static void start_download(Frontend *ui, bool video)
{
    Download download =
    {
        .url = ui->url, .folder = ui->folder, .video = video, .playlist = ui->playlist != 0,
        .format = video ? VIDEO_FORMATS[ui->video_format] : AUDIO_FORMATS[ui->audio_format],
        .quality = video ? VIDEO_QUALITIES[ui->video_quality] : AUDIO_QUALITIES[ui->audio_quality]
    };
    ui->process = download_start(&download);
    if (!ui->process)
    {
        SDL_snprintf(ui->status, sizeof(ui->status), "%s", SDL_GetError());
        ui->video_pending = false;
        return;
    }
    SDL_strlcpy(ui->status, video ? "Downloading video..." : "Downloading audio...", sizeof(ui->status));
}

void begin_download(Frontend *ui)
{
    ui->video_pending = ui->mode == save_both;
    start_download(ui, ui->mode == save_video);
}

bool update_download(Frontend *ui)
{
    int status;
    if (!ui->process || !SDL_WaitProcess(ui->process, false, &status)) return false;

    SDL_DestroyProcess(ui->process);
    ui->process = NULL;

    if (status != 0)
    {
        ui->video_pending = false;
        SDL_snprintf(ui->status, sizeof(ui->status), "Download failed (yt-dlp exit code %d).", status);
    }
    else if (ui->video_pending)
    {
        ui->video_pending = false;
        start_download(ui, true);
    }
    else
    {
        SDL_strlcpy(ui->status, "Download complete.", sizeof(ui->status));
    }

    return true;
}
