#include "raylib.h"
#include "rcamera.h"
#include "player.h"
#include "sky.h"
#include "map.h"
#include "phys.h"
#include "disp.h"
#include "editor.h"
#include "camera.h"
#include "crosshair.h"
#include "debug.h"

static void update_animations(struct player *player, float *frame, float dt)
{
    update_player_animation(player, frame, dt);
}

static void update_movement(struct player *player, struct camera *camera, Vector3 forward,
    Vector3 right, float dt)
{
    /*
        This method allows multiple keys to be pressed at once.
    */

    int keys[] = {KEY_W, KEY_S, KEY_D, KEY_A, KEY_SPACE, KEY_LEFT_SHIFT};
    enum direction directions[] = {DIRECTION_FORWARD, DIRECTION_BACKWARD,
        DIRECTION_RIGHT, DIRECTION_LEFT, DIRECTION_TOP, DIRECTION_BOTTOM};

    for (int i = 0; i < 6; i++) {
        if (!IsKeyDown(keys[i])) {
            continue;
        }

        if (DEBUG_MODE && editor_mode_enabled()) {
            move_camera(camera, directions[i], dt);
        } else {
            move_player(player, directions[i], forward, right, dt);
        }
    }
}

static void update(struct camera *camera, struct player *player, float *frame,
    struct map *map, struct crosshair *crosshair)
{
    float dt = GetFrameTime();

    if (IsKeyPressed(KEY_F11)) {
        ToggleFullscreen();
    }

    if (DEBUG_MODE && IsKeyDown(KEY_LEFT_CONTROL) && IsKeyPressed(KEY_E)) {
        toggle_editor_mode();
        set_camera_mode(camera, editor_mode_enabled() ? CAMERA_MODE_FREE : CAMERA_MODE_THIRD_PERSON);
    }

    Vector3 camera_forward;
    Vector3 camera_right;
    orbit_camera(camera);
    get_move_basis(camera, &camera_forward, &camera_right);

    update_movement(player, camera, camera_forward, camera_right, dt);
    apply_gravity(player, map, dt);

    if (DEBUG_MODE) {
        editor_handle_input(crosshair, camera, map);
    }

    crosshair->position = (Vector2){
        (float)(GetScreenWidth() / 2.0),
        (float)(GetScreenHeight() / 2.0)
    };

    camera_follow(camera, player->pos);

    update_animations(player, frame, dt);
}

static void draw(struct camera *camera, struct player *player, struct sky *sky,
    struct map *map, struct crosshair *crosshair)
{
    BeginDrawing();
        ClearBackground(BLACK);

        BeginMode3D(camera->info);
            draw_sky(sky);
            draw_map(map);
            draw_player(player);

            if (DEBUG_MODE && editor_mode_enabled()) {
                editor_draw_elements();
            }
        EndMode3D();

        if (DEBUG_MODE && editor_mode_enabled()) {
            draw_editor_ui();
            draw_crosshair(crosshair);
        }
    EndDrawing();
}

int main()
{
    if (!DEBUG_MODE) {
        SetTraceLogLevel(LOG_ERROR);
    }

    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Angvahd");

    struct player *player = load_player("assets/models/Naeth.gltf");
    struct sky *sky = load_sky("assets/shaders/skybox.vs", "assets/shaders/skybox.fs",
        "assets/textures/skybox.png", "assets/shaders/cubemap.vs", "assets/shaders/cubemap.fs");
    struct map *map = load_map("assets/textures/heightmap.png", "assets/textures/colormap.png");
    struct camera *camera = create_camera(
        (Vector3){0.0f, 7.0f, 15.0f},
        (Vector3){0.0f, 2.5f, 0.0f},
        (Vector3){0.0f, 1.0f, 0.0f},
        60.0f,
        CAMERA_PERSPECTIVE,
        CAMERA_MODE_THIRD_PERSON
    );
    struct crosshair *crosshair = load_crosshair("assets/textures/crosshair.png",
        (Vector2){
            (float)(GetScreenWidth() / 2.0),
            (float)(GetScreenHeight() / 2.0)
        }
    );

    if (DEBUG_MODE) {
        init_editor();
    }

    float frame = 0.0f;

    /*
        Put the player on the ground.
    */
    player->pos.y = get_ground(map, player->pos);

    DisableCursor();
    SetTargetFPS(FPS);

    while (!WindowShouldClose()) {
        update(camera, player, &frame, map, crosshair);
        draw(camera, player, sky, map, crosshair);
    }

    if (DEBUG_MODE) {
        close_editor();
    }
    unload_crosshair(crosshair);
    free_camera(camera);
    unload_map(map);
    unload_sky(sky);
    unload_player(player);
    CloseWindow();
}