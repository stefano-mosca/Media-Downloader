#ifndef WIDGET_H
#define WIDGET_H

#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>

#define WIDTH 960
#define HEIGHT 720
#define HEXCOLOR(color)    \
    (color >> 24) & 0xFF,  \
    (color >> 16) & 0xFF,  \
    (color >> 8)  & 0xFF,  \
    (color >> 0)  & 0xFF   \

typedef enum WidgetType { wd_panel, wd_image, wd_text, wd_input, wd_button, wd_choices } WidgetType;

typedef struct
{
    WidgetType type;
    SDL_FRect rect;
    bool visible;
    int id;
    const char *text;

    union
    {
        SDL_Texture *texture;
        bool active;
        struct { bool focused, selected; } input;
        struct
        {
            const char *const *values;
            size_t count;
            size_t *selected;
        } choices;
    };
} Widget;

typedef struct
{
    char *string;
    SDL_Texture *texture;
    float scale;
    int clip_width;
} Label;

typedef struct
{
    SDL_Renderer *renderer;
    TTF_Font *font;
    float scale;
    Label labels[64];
    size_t label_count;
} WidgetRenderer;

void widget_render(const Widget *w, WidgetRenderer *r);
bool widget_click(const Widget *w, SDL_FPoint point);
void widget_renderer_destroy(WidgetRenderer *r);

#endif
