#include <SDL2/SDL.h>

#include "variables.h"

#ifndef INTERFACE_H
#define INTERFACE_H

typedef void (*ButtonFunction)(void *userdata);

typedef struct {
    char *name;
    SDL_Rect *rect;
    ButtonFunction function;
	void *userdata;
	bool active;
} Button;

extern Button button_list[BUTTONS];
extern int buttons_count;

void create_button(const char *name, const char *rect_name, ButtonFunction function, void *userdata);


typedef struct {
    char *name;
    SDL_Texture *texture;
} Texture;

extern Texture texture_list[TEXTURES];

extern int textures_count;

void create_texture(const char *name, const char *path);

void destroy_texture(const char *name);

void draw_texture(const char *rect_name, const char *texture_name);

SDL_Texture *get_texture(const char *name);


typedef struct {
    char *name;
    SDL_Texture *texture;
    char *text;
    int size;
} Text;

extern Text text_list[TEXTS];

extern int texts_count;

void create_text(const char *name, const char *text, const char *font_path, int size, SDL_Color color);

void draw_text(const char *text_name, const char *rect_name);

void set_text(const char *name, const char *text, const char *font_path, int size, SDL_Color color);

SDL_Texture *get_text(const char *name);

#endif
