#include <widget.h>

static void label(WidgetRenderer *r, SDL_FRect rect, const char *text, bool centered)
{
    if (!text || !*text) return;
    if (r->label_count >= SDL_arraysize(r->labels)) return;
    Label *slot = &r->labels[r->label_count++];
    int clip_width = centered ? 0 : (int) SDL_ceilf(rect.w * r->scale);
    if (!slot->string || SDL_strcmp(slot->string, text) || slot->scale != r->scale || slot->clip_width != clip_width)
    {
        SDL_Color color = { HEXCOLOR(0xF5F7FAFF) };
        SDL_Surface *surface = TTF_RenderText_Blended(r->font, text, 0, color);
        if (!surface) return;
        SDL_Surface *visible = surface;
        if (clip_width > 0 && surface->w > clip_width)
        {
            Uint8 *pixels = surface->pixels;
            size_t offset = (size_t) (surface->w - clip_width) * SDL_BYTESPERPIXEL(surface->format);
            visible = SDL_CreateSurfaceFrom(clip_width, surface->h, surface->format, pixels + offset, surface->pitch);
        }
        SDL_Texture *texture = visible ? SDL_CreateTextureFromSurface(r->renderer, visible) : NULL;
        if (visible != surface) SDL_DestroySurface(visible);
        SDL_DestroySurface(surface);
        if (!texture) return;
        char *string = SDL_strdup(text);
        if (!string)
        {
            SDL_DestroyTexture(texture);
            return;
        }
        SDL_DestroyTexture(slot->texture);
        SDL_free(slot->string);
        slot->texture = texture;
        slot->string = string;
        slot->scale = r->scale;
        slot->clip_width = clip_width;
    }

    float width = (float) slot->texture->w / r->scale;
    float height = (float) slot->texture->h / r->scale;
    float x = rect.x;
    float y = rect.y + (rect.h - height) / 2.0f;
    if (centered) x += (rect.w - width) / 2.0f;
    else if (width > rect.w) x -= width - rect.w;

    SDL_Rect clip = { (int) rect.x, (int) rect.y, (int) rect.w, (int) rect.h };
    SDL_FRect dst = { SDL_roundf(x * r->scale) / r->scale, SDL_roundf(y * r->scale) / r->scale, width, height };
    SDL_SetRenderClipRect(r->renderer, &clip);
    SDL_RenderTexture(r->renderer, slot->texture, NULL, &dst);
    SDL_SetRenderClipRect(r->renderer, NULL);
}

static void button(WidgetRenderer *r, SDL_FRect rect, const char *text, bool active)
{
    SDL_SetRenderDrawColor(r->renderer, HEXCOLOR(0x1D232CFF));
    SDL_RenderFillRect(r->renderer, &rect);
    if (active)
    {
        SDL_SetRenderDrawColor(r->renderer, HEXCOLOR(0xEF8585FF));
        SDL_RenderRect(r->renderer, &rect);
    }
    label(r, rect, text, true);
}

static SDL_FRect choice_rect(const Widget *w, size_t i)
{
    float width = w->rect.w / (float) w->choices.count;
    return (SDL_FRect){ w->rect.x + (float) i * width, w->rect.y + 26, width - 2, w->rect.h - 26 };
}

void widget_render(const Widget *w, WidgetRenderer *r)
{
    if (!w->visible) return;

    switch (w->type)
    {
        case wd_panel:
            SDL_SetRenderDrawColor(r->renderer, HEXCOLOR(0x161B23FF));
            SDL_RenderFillRect(r->renderer, &w->rect);
            break;
        case wd_image:
            SDL_RenderTexture(r->renderer, w->texture, NULL, &w->rect);
            break;
        case wd_text:
            label(r, w->rect, w->text, false);
            break;
        case wd_button:
            button(r, w->rect, w->text, w->active);
            break;
        case wd_input:
        {
            button(r, w->rect, NULL, w->input.focused);
            if (w->input.focused && w->input.selected)
            {
                SDL_SetRenderDrawColor(r->renderer, HEXCOLOR(0x435169FF));
                SDL_RenderFillRect(r->renderer, &w->rect);
            }
            SDL_FRect text = w->rect;
            text.x += 10;
            text.w -= 22;
            label(r, text, w->text, false);
            break;
        }
        case wd_choices:
        {
            SDL_FRect title = w->rect;
            title.h = 22;
            label(r, title, w->text, false);
            for (size_t i = 0; i < w->choices.count; ++i)
            {
                button(r, choice_rect(w, i), w->choices.values[i], i == *w->choices.selected);
            }
            break;
        }
        default:
            break;
    }
}

bool widget_click(const Widget *w, SDL_FPoint point)
{
    if (!w->visible || !SDL_PointInRectFloat(&point, &w->rect)) return false;

    if (w->type == wd_choices)
    {
        for (size_t i = 0; i < w->choices.count; ++i)
        {
            SDL_FRect rect = choice_rect(w, i);
            if (SDL_PointInRectFloat(&point, &rect))
            {
                *w->choices.selected = i;
                return true;
            }
        }
    }

    return w->type == wd_input || w->type == wd_button;
}

void widget_renderer_destroy(WidgetRenderer *r)
{
    for (size_t i = 0; i < SDL_arraysize(r->labels); ++i)
    {
        SDL_DestroyTexture(r->labels[i].texture);
        SDL_free(r->labels[i].string);
    }
}
