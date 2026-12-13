#include "rects.h"
#include "interface.h"
#include "main.h"

void create_main_page()
{
    create_rect("border", 0, 0, 110, 110);

    create_rect("off_rect", 0, 0, 100, 100);
    create_rect("update_rect", 0, 0, 100, 100);
    create_rect("shop_rect", 0, 0, 100, 100);
    create_rect("menu_rect", 0, 0, 100, 100);
    create_rect("settings_rect", 0, 0, 100, 100);

    create_rect("splash_rect", 140, 120, 512, 128);

    create_texture("off", "./off_icon.svg");
    create_texture("update", "./update.svg");
    create_texture("shop", "./shop.svg");
    create_texture("menu", "./menu.svg");
    create_texture("settings", "./settings.svg");
    create_texture("splash", "./splash.png");
}

void draw_main_page()
{
    draw_texture("splash_rect", "splash");
    draw_texture("splash_rect", "splash");
    for ( int x = 105; x < 600; x += 120 )
    {
        set_rect("off_rect", x + 5, 295, 100, 100); 

        set_rect("border", x, 290, 110, 110); 
        draw_color("border", 255, 255, 255, 0 ); 
        if ( x == 105 ) 
        {

            draw_color("off_rect", 0, 3, 32, 0 );
            set_rect("off_rect", x + 5, 295, 100, 100);
            draw_texture("off_rect", "off");
        }
        if ( x == 225 ) 
        {

            draw_color("off_rect", 0, 3, 32, 0 );
            set_rect("update_rect", x + 5, 295, 100, 100);
            draw_texture("update_rect", "update");
        }
        if ( x == 345 ) 
        {

            draw_color("off_rect", 0, 3, 32, 0 );
            set_rect("menu_rect", x + 5, 295, 100, 100);
            draw_texture("menu_rect", "menu");
        }
        if ( x == 465 )
        {

            draw_color("off_rect", 0, 3, 32, 0 );
            set_rect("settings_rect", x + 5, 295, 100, 100);
            draw_texture("settings_rect", "settings");
        }
        if ( x == 585 ) 
        {

            draw_color("off_rect", 0, 3, 32, 0 );
            set_rect("shop_rect", x + 5, 295, 100, 100);
            draw_texture("shop_rect", "shop");
        }
    }
    set_rect("off_rect", 110, 295, 100, 100);
}



