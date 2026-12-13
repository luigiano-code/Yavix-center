#define _POSIX_C_SOURCE 200809L

#include <SDL2/SDL.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>

#include "variables.h"
#include "graphics.h"
#include "rects.h"

int rects_count = 0;
Rect rect_list[RECTS];

void create_rect(const char *name, int x, int y, int w, int h)
{
    rect_list[rects_count].name = strdup(name);

    rect_list[rects_count].rect.x = x;
    rect_list[rects_count].rect.y = y;
    rect_list[rects_count].rect.w = w;
    rect_list[rects_count].rect.h = h;

    rects_count++;
}

void draw_color(const char *rect_name, Uint8 r, Uint8 g, Uint8 b, Uint8 a)
{
    SDL_Rect *rect = get_rect(rect_name);

    if (rect == NULL)
        return;

    SDL_SetRenderDrawColor(renderer, r, g, b, a);
    SDL_RenderFillRect(renderer, rect);
}

void set_rect(const char *name, int x, int y, int w, int h)
{
    SDL_Rect *rect = get_rect(name);

    if (rect == NULL)
        return;

    rect->x = x;
    rect->y = y;
    rect->w = w;
    rect->h = h;

}

SDL_Rect *get_rect(const char *name)
{
    for (int i = 0; i < rects_count; i++)
    {
        if (strcmp(rect_list[i].name, name) == 0)
        {
            return &rect_list[i].rect;
        }
    }

    return NULL;
}
