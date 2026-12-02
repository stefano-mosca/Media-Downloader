#ifndef FRONTEND_H
#define FRONTEND_H

#include <widget.h>

enum SaveMode { save_audio, save_video, save_both };
enum FormAction { action_none, action_edit, action_paste, action_download, action_folder };

typedef struct
{
    SDL_Window *window;
    WidgetRenderer graphics;
    SDL_Texture *logo;
    SDL_Process *process;
    char url[8192];
    char status[256];
    char *folder;
    size_t mode, playlist;
    size_t audio_format, audio_quality;
    size_t video_format, video_quality;
    bool editing, selected, choosing, video_pending, quit;
} Frontend;

int frontend_run(void);
bool frontend_event(Frontend *ui, SDL_Event *event);
enum FormAction frontend_form(Frontend *ui, const SDL_FPoint *point);
void begin_download(Frontend *ui);
bool update_download(Frontend *ui);

#endif
