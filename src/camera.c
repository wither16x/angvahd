#include "camera.h"
#include "rcamera.h"
#include "raymath.h"
#include <stdlib.h>

struct camera *create_camera(Vector3 pos, Vector3 target, Vector3 up, float fovy,
    int projection, enum camera_mode mode)
{
    struct camera *camera = malloc(sizeof(*camera));

    camera->info.position = pos;
    camera->info.target = target;
    camera->info.up = up;
    camera->info.fovy = fovy;
    camera->info.projection = projection;

    camera->mode = mode;

    return camera;
}

void free_camera(struct camera *camera)
{
    free(camera);
}

void orbit_camera(struct camera *camera)
{
    bool rotate_around_target = camera->mode != CAMERA_MODE_FREE;

    Vector2 mouse = GetMouseDelta();
    CameraYaw(&camera->info, -mouse.x * 0.003f, rotate_around_target);
    CameraPitch(&camera->info, -mouse.y * 0.003f, true, rotate_around_target, false);
}

void get_move_basis(struct camera *camera, Vector3 *forward, Vector3 *right)
{
    Vector3 camera_forward = GetCameraForward(&camera->info);
    camera_forward.y = 0.0f;
    camera_forward = Vector3Normalize(camera_forward);

    *forward = camera_forward;
    *right = GetCameraRight(&camera->info);
}

void camera_follow(struct camera *camera, Vector3 target)
{
    if (camera->mode == CAMERA_MODE_FREE) {
        return;
    }

    Vector3 new_target = Vector3Add(target, (Vector3){0.0f, 2.5f, 0.0f});
    Vector3 delta = Vector3Subtract(new_target, camera->info.target);
    camera->info.target = new_target;
    camera->info.position = Vector3Add(camera->info.position, delta);
}

void move_camera(struct camera *camera, enum direction direction, float dt)
{
    if (camera->mode != CAMERA_MODE_FREE) {
        return;
    }

    float step = 30.0f * dt;

    switch (direction) {
    case DIRECTION_FORWARD:
        CameraMoveForward(&camera->info, step, true);
        break;
    case DIRECTION_BACKWARD:
        CameraMoveForward(&camera->info, -step, true);
        break;
    case DIRECTION_RIGHT:
        CameraMoveRight(&camera->info, step, true);
        break;
    case DIRECTION_LEFT:
        CameraMoveRight(&camera->info, -step, true);
        break;
    case DIRECTION_TOP:
        CameraMoveUp(&camera->info, step);
        break;
    case DIRECTION_BOTTOM:
        CameraMoveUp(&camera->info, -step);
        break;
    }
}

void set_camera_mode(struct camera *camera, enum camera_mode new_mode)
{
    camera->mode = new_mode;
}