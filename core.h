#ifndef CORE_H
#define CORE_H

#include <SDL2/SDL.h>
#include <stdbool.h>

int start(void);

extern int mouse_x;
extern int mouse_y;

extern int scroll;

bool is_key_pressed(SDL_Scancode key);
bool wait(Uint32 time);

#endif
