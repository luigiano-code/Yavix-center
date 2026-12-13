#include "rects.h"
#include "interface.h"
#include "main.h"

#include "core.h"
#include "updates.h"

char updates[MAX_UPDATES][512];
int updates_count = 0;

void check_updates(void)
{
    FILE *fp = popen("checkupdates", "r");

    if (fp == NULL)
        return;

    updates_count = 0;

    char line[512];

    while (fgets(line, sizeof(line), fp))
    {
        if (updates_count >= MAX_UPDATES)
            break;

        line[strcspn(line, "\n")] = '\0';

        strcpy(updates[updates_count], line);
        updates_count++;
    }

    pclose(fp);
}

void create_update_page()
{
    check_updates();

    create_rect("aside", 0, 0, 200, 500);
    create_rect("update_button_rect", 400, 405, 200, 60);
    create_texture("button", "./button.svg");
    create_text("update_button_text", "update", "font.ttf", 20, (SDL_Color){255, 255, 255, 255});

    create_rect("packet_rect", 0, 0, 0, 0);
    create_text("packet_text", "1234567890-1234567890-1234567890", "font.ttf", 16, (SDL_Color){255, 255, 255, 255});
    create_rect("scroll_rect", 250, 50, 500, 300);

}
int scroll_height = 0;

void draw_update_page()
{
    set_rect("update_button_rect", 395, 400, 210, 70);

    draw_color("aside", 19, 19, 40, 0);

    draw_color("scroll_rect", 19, 19, 40, 0);

    scroll_height += scroll;
    for (int i = 0; i < updates_count; i++)
    {
        set_rect("packet_rect", 250, 50 + ( ( i + scroll_height ) * 50), 500, 50);
        if ( ( ( i + scroll_height ) * 50 ) <= 250 && ( ( i + scroll_height ) * 50 ) >= 0 )
        {
            set_text("packet_text", updates[i], "font.ttf", 12, (SDL_Color){255, 255, 255, 255});
            draw_text("packet_text", "packet_rect");
        }
    }

    set_rect("update_button_rect", 395, 400, 210, 70);
    draw_color("update_button_rect", 104, 242, 132, 0 );
    set_rect("update_button_rect", 400, 405, 200, 60);
    draw_color("update_button_rect", 0, 3, 32, 0 );
    draw_text("update_button_text", "update_button_rect");
    draw_texture("update_button_rect", "invisible");
}



