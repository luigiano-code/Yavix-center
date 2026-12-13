#ifndef PHYSICS_H
#define PHYSICS_H

bool is_coliding(const char *rect_a_name, const char *rect_b_name);
void add_physics_object(char *object_name);
void set_physics_object(
    char *object_name,
    float acc_x,
    float acc_y,
    float x_vel,
    float y_vel
);
void physics_movement(char *move_object, char *list[]);

extern char *coliding_objects[32];
extern int coliding_object_count;

#endif
