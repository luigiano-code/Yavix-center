#include <stdbool.h>
#include <string.h>

#include "rects.h"
#include "physics.h"

bool is_coliding(const char *rect_a_name, const char *rect_b_name)
{   
    int a_pos_x;
    int a_pos_y;
    int a_width;
    int a_height;

    int b_pos_x;
    int b_pos_y;
    int b_width;
    int b_height;

    for (int i = 0; i < rects_count; i++)
    {
        if (strcmp(rect_list[i].name, rect_a_name) == 0)
        {
            a_pos_x = rect_list[i].rect.x;
            a_pos_y = rect_list[i].rect.y;
            a_width = rect_list[i].rect.w;
            a_height = rect_list[i].rect.h;
        }
    }

    for (int i = 0; i < rects_count; i++)
    {
        if (strcmp(rect_list[i].name, rect_b_name) == 0)
        {
            b_pos_x = rect_list[i].rect.x;
            b_pos_y = rect_list[i].rect.y;
            b_width = rect_list[i].rect.w;
            b_height = rect_list[i].rect.h;
        }
    }
    if (
            ( a_pos_x + a_width ) > b_pos_x &&
            a_pos_x < ( b_pos_x + b_width ) &&
            ( a_pos_y + a_height ) > b_pos_y &&
            a_pos_y < ( b_pos_y + b_height )
    )
    {
        return true;

    } 
    return false;
}


char *coliding_objects[32];
int coliding_object_count =0;

typedef struct {
    char *name;
    float acc_x;
    float acc_y;
    float x_vel;
    float y_vel;
} PhysicsObject;

PhysicsObject objects[RECTS];
int object_count = 0;

void add_physics_object(char *object_name)
{
    objects[object_count].name = object_name;
    objects[object_count].acc_x = 0.0f;
    objects[object_count].acc_y = 0.0f;
    objects[object_count].x_vel = 0.0f;
    objects[object_count].y_vel = 0.0f;

    object_count ++;
}

void set_physics_object(
    char *object_name,
    float acc_x,
    float acc_y,
    float x_vel,
    float y_vel
)
{
    for (int i = 0; i < object_count; i++)
    {
        if (strcmp(objects[i].name, object_name) == 0)
        {
            objects[i].acc_x = acc_x;
            objects[i].acc_y = acc_y;
            objects[i].x_vel = x_vel;
            objects[i].y_vel = y_vel;
        }
    }
}
void physics_movement(char *move_object, char *list[])
{
    int object_location;
    for (int i = 0; i < object_count; i++)
    {
        if (strcmp(objects[i].name, move_object) == 0)
        {
            object_location = i;
        }
    }
    float acc_x = objects[object_location].acc_x;
    float acc_y = objects[object_location].acc_y;

    objects[object_location].y_vel += acc_y;
    objects[object_location].x_vel += acc_x; 

    SDL_Rect *object_rect = get_rect(move_object);
    for ( int i = 0; i < coliding_object_count; i++ )
    {
        SDL_Rect *object_ground = get_rect(list[i]);

        object_rect->y += objects[object_location].y_vel;
        if ( is_coliding(list[i], move_object) )
        {
            if ( objects[object_location].y_vel > 0 )
            {
                object_rect->y = object_ground->y - object_ground->h;
                objects[object_location].y_vel = 0;
                objects[object_location].acc_y = 0;
            }
            if ( objects[object_location].y_vel < 0 )
            {
                object_rect->y = object_ground->y + object_ground->h;
                objects[object_location].y_vel = 0;
                objects[object_location].acc_y = 0;
            }
        }

        object_rect->x += objects[object_location].x_vel;
        if ( is_coliding(list[i], move_object) )
        {
            if ( objects[object_location].x_vel > 0 )
            {
                object_rect->x = object_ground->x - object_ground->w;
                objects[object_location].x_vel = 0;
                objects[object_location].acc_x = 0;
            }
            if ( objects[object_location].x_vel < 0 )
            {
                object_rect->x = object_ground->x + object_ground->w;
                objects[object_location].x_vel = 0;
                objects[object_location].acc_x = 0;
            }
        }
    }
}


