#include "variables.h"
#include <SDL2/SDL.h>

#ifndef GRAPHICS_H
#define GRAPHICS_H

extern SDL_Window *window;
extern SDL_Renderer *renderer;

bool init_graphics(void);

#endif
