#define _POSIX_C_SOURCE 200809L

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>
#include <SDL2/SDL_ttf.h>

#include "variables.h"
#include "graphics.h"
#include "interface.h"
#include "rects.h"

Button button_list[BUTTONS];
int buttons_count = 0;

int textures_count = 0;
Texture texture_list[TEXTURES];

int texts_count = 0;
Text text_list[TEXTS];

void create_button(const char *name, const char *rect_name, ButtonFunction function, void *userdata)
{
    button_list[buttons_count].name = strdup(name);
    button_list[buttons_count].rect = get_rect(rect_name);
    button_list[buttons_count].function = function;
	button_list[buttons_count].userdata = userdata;

    buttons_count++;
}

/*
=============
   TEXTURES
=============
*/
void create_texture(const char *name, const char *path)
{
    SDL_Texture *texture = IMG_LoadTexture(renderer, path);

    if (texture == NULL)
    {
        return;
    }
	
    texture_list[textures_count].name = strdup(name);
	
    texture_list[textures_count].texture = texture;
    
    textures_count ++;
}

void destroy_texture(const char *name)
{
    for (int i = 0; i < textures_count; i++)
    {
        if (texture_list[i].name != NULL &&
            strcmp(texture_list[i].name, name) == 0)
        {
            SDL_DestroyTexture(texture_list[i].texture);

            free(texture_list[i].name);
            texture_list[i].name = NULL;
            texture_list[i].texture = NULL;

            return;
        }
    }
}

void draw_texture(const char *rect_name, const char *texture_name)
{
    SDL_Rect *rect = get_rect(rect_name);
    SDL_Texture *texture = get_texture(texture_name);

    if (rect == NULL || texture == NULL)
        return;

    SDL_RenderCopy(renderer, texture, NULL, rect);
    for (int i = 0; i < buttons_count; i++)
    {
        if ( button_list[i].rect == rect )
        {
            button_list[i].active = true;
        }
    }
}

SDL_Texture *get_texture(const char *name)
{
    for (int i = 0; i < textures_count; i++)
    {
        if (strcmp(texture_list[i].name, name) == 0)
        {
            return texture_list[i].texture;
        }
    }

    return NULL;
}
/*
===========
   TEXTS
===========
*/

void create_text(const char *name, const char *text, const char *font_path, int size, SDL_Color color)
{

    TTF_Font *font = TTF_OpenFont(font_path, size);

    if (font == NULL)
    {
        printf("ERROR loading font %s: %s\n",
               font_path, TTF_GetError());
        return;
    }

    SDL_Surface *surface =
        TTF_RenderUTF8_Blended(font, text, color);

    if (surface == NULL)
    {
        printf("ERROR creating text: %s\n", TTF_GetError());
        TTF_CloseFont(font);
        return;
    }

    SDL_Texture *texture =
        SDL_CreateTextureFromSurface(renderer, surface);

    SDL_FreeSurface(surface);
    TTF_CloseFont(font);

    if (texture == NULL)
    {
        printf("ERROR creating text texture: %s\n",
               SDL_GetError());
        return;
    }

    text_list[texts_count].name = strdup(name);
    text_list[texts_count].text = strdup(text);
    text_list[texts_count].texture = texture;
    text_list[texts_count].size = size;

    texts_count++;
}

void draw_text(const char *text_name, const char *rect_name)
{
    SDL_Texture *texture = get_text(text_name);
    SDL_Rect *rect = get_rect(rect_name);

    if (texture == NULL || rect == NULL)
        return;

    int text_width;
    int text_height;

    char *text_from_label;
    int fontsize;

    for ( int i = 0; i < texts_count; i++ )
    {
        if (strcmp(text_list[i].name, text_name) == 0)
        {
            text_from_label = text_list[i].text;
            fontsize = text_list[i].size;
        }
    }

    TTF_Font *font = TTF_OpenFont("font.ttf", fontsize);

    TTF_SizeUTF8(font, text_from_label, &text_width, &text_height);

    int extra_w = rect->w - text_width;
    int extra_h = rect->h - text_height;

    SDL_Rect text_rect;

    text_rect.x = rect->x + ( extra_w / 2 );
    text_rect.y = rect->y + ( extra_h / 2 );
    text_rect.w = text_width;
    text_rect.h = text_height;

    SDL_RenderCopy(renderer, texture, NULL, &text_rect);
    TTF_CloseFont(font);
}

void set_text(const char *name, const char *text, const char *font_path, int size, SDL_Color color)
{
    for (int i = 0; i < texts_count; i++)
    {
        if (strcmp(text_list[i].name, name) == 0)
        {
            TTF_Font *font = TTF_OpenFont(font_path, size);

            if (font == NULL)
            {
                printf("ERROR loading font %s: %s\n",
                       font_path, TTF_GetError());
                return;
            }

            SDL_Surface *surface =
                TTF_RenderUTF8_Blended(font, text, color);

            if (surface == NULL)
            {
                printf("ERROR creating text: %s\n", TTF_GetError());
                TTF_CloseFont(font);
                return;
            }

            SDL_DestroyTexture(text_list[i].texture);

            text_list[i].texture =
                SDL_CreateTextureFromSurface(renderer, surface);

            free(text_list[i].text);
            text_list[i].text = strdup(text);
            text_list[i].size = size;

            SDL_FreeSurface(surface);
            TTF_CloseFont(font);

            return;
        }
    }
}

SDL_Texture *get_text(const char *name)
{
    for (int i = 0; i < texts_count; i++)
    {
        if (strcmp(text_list[i].name, name) == 0)
        {
            return text_list[i].texture;
        }
    }

    return NULL;
}
