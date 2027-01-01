#include "raylib.h"
#include "raymath.h"
#include "rcamera.h"
#include "player.h"
#include "sky.h"
#include "map.h"
#include "phys.h"
#include "disp.h"

static void update_animations(struct player *player, float *frame, float dt)
{
    update_player_animation(player, frame, dt);
}

static void update_movement(struct player *player, Vector3 forward, Vector3 right,
    float dt)
{
    if (IsKeyDown(KEY_W)) {
        move_player(player, DIRECTION_FORWARD, forward, right, dt);
    }
    if (IsKeyDown(KEY_S)) {
        move_player(player, DIRECTION_BACKWARD, forward, right, dt);
    }
    if (IsKeyDown(KEY_D)) {
        move_player(player, DIRECTION_RIGHT, forward, right, dt);
    }
    if (IsKeyDown(KEY_A)) {
        move_player(player, DIRECTION_LEFT, forward, right, dt);
    }
    if (IsKeyDown(KEY_SPACE)) {
        move_player(player, DIRECTION_TOP, forward, right, dt);
    }
}

static void update(Camera *camera, struct player *player, float *frame, struct map *map)
{
    float dt = GetFrameTime();

    if (IsKeyPressed(KEY_F11)) {
        ToggleFullscreen();
    }

    Vector2 mouse = GetMouseDelta();
    CameraYaw(camera, -mouse.x * 0.003f, true);
    CameraPitch(camera, -mouse.y * 0.003f, true, true, false);

    Vector3 camera_forward = GetCameraForward(camera);
    camera_forward.y = 0.0f;
    camera_forward = Vector3Normalize(camera_forward);
    Vector3 camera_right = GetCameraRight(camera);

    update_movement(player, camera_forward, camera_right, dt);
    apply_gravity(player, map, dt);

    Vector3 new_target = Vector3Add(player->pos, (Vector3){0.0f, 2.5f, 0.0f});
    Vector3 delta = Vector3Subtract(new_target, camera->target);
    camera->target = new_target;
    camera->position = Vector3Add(camera->position, delta);

    update_animations(player, frame, dt);
}

static void draw(Camera *camera, struct player *player, struct sky *sky, struct map *map)
{
    BeginDrawing();
        ClearBackground(SKYBLUE);

        BeginMode3D(*camera);
            draw_sky(sky);
            // DrawGrid(50, 2.0f);
            draw_map(map);
            draw_player(player);
        EndMode3D();
    EndDrawing();
}

int main()
{
#ifndef BUILD_TYPE_DEBUG
    SetTraceLogLevel(LOG_ERROR);
#endif
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Angvahd");

    struct player *player = load_player("assets/models/Naeth.gltf");
    struct sky *sky = load_sky("assets/shaders/skybox.vs", "assets/shaders/skybox.fs",
        "assets/textures/skybox.png", "assets/shaders/cubemap.vs", "assets/shaders/cubemap.fs");
    struct map *map = load_map("assets/textures/heightmap.png", "assets/textures/colormap.png");

    Camera camera = {
        .position = {0.0f, 7.0f, 15.0f},
        .target = {0.0f, 2.5f, 0.0f},
        .up = {0.0f, 1.0f, 0.0f},
        .fovy = 60.0f,
        .projection = CAMERA_PERSPECTIVE
    };

    float frame = 0.0f;

    /*
        Put the player on the ground.
    */
    player->pos.y = get_ground(map, player->pos);

    DisableCursor();
    SetTargetFPS(FPS);

    while (!WindowShouldClose()) {
        update(&camera, player, &frame, map);
        draw(&camera, player, sky, map);
    }

    unload_map(map);
    unload_sky(sky);
    unload_player(player);
    CloseWindow();
}