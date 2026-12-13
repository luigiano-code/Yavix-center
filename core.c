#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <stdbool.h>
#include <string.h>

#include "variables.h"
#include "graphics.h"
#include "interface.h"
#include "main.h"

int mouse_x = 0;
int mouse_y = 0;

int scroll = 0;

bool is_key_pressed(SDL_Scancode key)
{
    const Uint8 *keyboard = SDL_GetKeyboardState(NULL);
    return keyboard[key];
}

Uint32 timer = 0;

bool wait(Uint32 time)
{
    if (SDL_GetTicks() - timer >= time)
    {
        timer = SDL_GetTicks();
        return true;
    }
    return false;
}

int start() 
{

    bool running = true;
    SDL_Event event;
    while (running)
    {        
        
        scroll = 0;
        while (SDL_PollEvent(&event)) 
        {
            if (event.type == SDL_QUIT) 
            {
                running = false;
            }
            if (event.type == SDL_MOUSEWHEEL)
            {
                if (event.wheel.y > 0)
                {
                    scroll = 1;
                }
                else if (event.wheel.y < 0)
                {
                    scroll = -1;
                }
            }
			if (event.type == SDL_MOUSEBUTTONDOWN &&
				event.button.button == SDL_BUTTON_LEFT)
			{
				for (int i = 0; i < buttons_count; i++)
				{
					SDL_Rect *rect = button_list[i].rect;
					int btn_x = rect->x;
					int btn_y = rect->y;
					int btn_w = rect->w;
					int btn_h = rect->h;
	
					if ( event.button.x >= btn_x && event.button.x <= btn_x + btn_w
						&& event.button.y >= btn_y && event.button.y <= btn_y + btn_h 
						&& button_list[i].active)
					{
						button_list[i].function(button_list[i].userdata);
					}
					if ( event.button.x >= btn_x && event.button.x <= btn_x + btn_w
						&& event.button.y >= btn_y && event.button.y <= btn_y + btn_h )
					{
						button_list[i].active = false;
					}

					mouse_x = event.button.x;
					mouse_y = event.button.y;
				}
			}
        }
		SDL_RenderClear(renderer);
        for (int i = 0; i < buttons_count; i++)
        {
            button_list[i].active = false;
        }
		in_loop();
        // doing something
        SDL_RenderPresent(renderer);
    }

	on_shutdown();

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);

    IMG_Quit();
    SDL_Quit();

    return 0;
}
