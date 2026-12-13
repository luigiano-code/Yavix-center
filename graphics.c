#define _POSIX_C_SOURCE 200809L

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>

#include "variables.h"
#include "graphics.h"
#include "interface.h"
#include "rects.h"

SDL_Window *window = NULL;
SDL_Renderer *renderer = NULL;

bool init_graphics(void)
{
    if (SDL_Init(SDL_INIT_VIDEO) < 0) 
    {
        return false;
    }

    if (IMG_Init(IMG_INIT_PNG) != IMG_INIT_PNG)
    {
        return 1;
    }

	TTF_Init();

	Uint32 flags = 0;

	if (fullscreen)
	{
		flags = SDL_WINDOW_FULLSCREEN_DESKTOP;
	}

	window = SDL_CreateWindow(
		window_name,
		SDL_WINDOWPOS_CENTERED,
		SDL_WINDOWPOS_CENTERED,
		screen_width,
		screen_height,
		flags
	);

    if (window == NULL) 
    {
        return false;
    }

    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
	/*
    if (renderer == NULL) {
        return false;
    }
	*/
	if (renderer == NULL) {
		SDL_Log("SDL_CreateRenderer failed: %s", SDL_GetError());
		return false;
	}

		SDL_Log("Renderer created successfully: %p", (void *)renderer);

    if ( enable_scaling )
    {
	    SDL_RenderSetLogicalSize(renderer, 640, 360);
    }
    return true;
}
