#ifndef DOWNLOAD_H
#define DOWNLOAD_H

#include <SDL3/SDL.h>

typedef struct
{
    const char *url;
    const char *folder;
    const char *format;
    const char *quality;
    bool video;
    bool playlist;
} Download;

SDL_Process *download_start(const Download *download);

#endif
