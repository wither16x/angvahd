#pragma once

#include "raylib.h"
#include "space.h"

enum camera_mode {
    CAMERA_MODE_THIRD_PERSON,
    CAMERA_MODE_FREE
};

struct camera {
    Camera info;
    enum camera_mode mode;
};

struct camera *create_camera(Vector3 pos, Vector3 target, Vector3 up, float fovy,
    int projection, enum camera_mode mode);
void free_camera(struct camera *camera);

void orbit_camera(struct camera *camera);
void get_move_basis(struct camera *camera, Vector3 *forward, Vector3 *right);

/*
    Does not work in free mode.
*/
void camera_follow(struct camera *camera, Vector3 target);

/*
    This is only allowed in free mode.
*/
void move_camera(struct camera *camera, enum direction direction, float dt);

void set_camera_mode(struct camera *camera, enum camera_mode new_mode);