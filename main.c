#include <time.h>
#include <stdio.h>
#include <SDL2/SDL.h>
#include <stdlib.h>

#include "core.h"
#include "variables.h"
#include "graphics.h"
#include "interface.h"
#include "rects.h"
#include "main.h"
#include "updates.h"

int gui = 0;

void change_gui(void *userdata)
{
    gui = (int)(intptr_t)userdata;
}

int run_cmd_thread(void *userdata)
{
    system((char *)userdata);
    printf("cmd finished\n");

    return 0;
}

void run_cmd(void *userdata)
{
    SDL_Thread *thread = SDL_CreateThread(
        run_cmd_thread,
        "CommandThread",
        userdata
    );

    if (thread)
        SDL_DetachThread(thread);
}


int main()
{
	srand(time(NULL));

    SDL_DisplayMode display;
    SDL_GetCurrentDisplayMode(0, &display);

	window_name      =   "";
	screen_width     =   800;
	screen_height    =   500;
    enable_scaling   =   false;
	fullscreen       =   false;

	init_graphics();

    create_texture("invisible", "./invisible.png");

    create_rect("background", 0, 0, 800, 500);

    create_main_page();
    create_update_page();

    create_button("off_page_button", "off_rect", change_gui, ( void *)1);
    create_button("update_page_button", "update_rect", change_gui, ( void *)2);
    create_button("update_button", "update_button_rect", run_cmd, "sudo pacman -Syu --noconfirm");

    start();
}

void in_loop()
{

    draw_color("background", 0, 3, 32, 0);

    if ( gui == 0 )
    {
        draw_main_page();
    }
    if ( gui == 2 )
    {
        draw_update_page();
    }
}

void on_shutdown()
{
    destroy_texture("off");
    destroy_texture("update");
    destroy_texture("shop");
    destroy_texture("menu");
    destroy_texture("settings");
    destroy_texture("splash");
    destroy_texture("button");
    destroy_texture("invisible");
}
