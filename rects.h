#include <SDL2/SDL.h>

#include "variables.h"

#ifndef RECTS_H
#define RECTS_H

typedef struct {
    char *name;
    SDL_Rect rect;
} Rect;

extern Rect rect_list[RECTS];
extern int rects_count;

void create_rect(const char *name, int x, int y, int w, int h);
void draw_color(const char *rect_name, Uint8 r, Uint8 g, Uint8 b, Uint8 a);
void set_rect(const char *name, int x, int y, int w, int h);
SDL_Rect *get_rect(const char *name);

#endif
