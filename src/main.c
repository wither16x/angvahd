#include "raylib.h"
#include "rlgl.h"
#include <math.h>

int main()
{
    SetConfigFlags(FLAG_MSAA_4X_HINT);
    InitWindow(1280, 720, "Angvahd");

    Model player_model = LoadModel("assets/Naeth.gltf");
    Vector3 player_position = {0.0f, 0.0f, 0.0f};
    int player_animations_count = 0;
    ModelAnimation *player_animations = LoadModelAnimations("assets/Naeth.gltf", &player_animations_count);

    Camera camera = {
        .position = {-50.0f, 0.0f, -50.0f},
        .target = {0.0f, 12.0f, 0.0f},
        .up = {0.0f, 1.0f, 0.0f},
        .fovy = 45.0f,
        .projection = CAMERA_FREE
    };

    float frame = 0.0f;

    SetTargetFPS(60);
    while (!WindowShouldClose()) {
        if (IsKeyPressed(KEY_W)) {
            player_position.z += 1;
        } else if (IsKeyPressed(KEY_S)) {
            player_position.z -= 1;
        } else if (IsKeyPressed(KEY_A)) {
            player_position.x -= 1;
        } else if (IsKeyPressed(KEY_D)) {
            player_position.x += 1;
        } else if (IsKeyPressed(KEY_RIGHT)) {
            camera.position.x += 10;
        } else if (IsKeyPressed(KEY_LEFT)) {
            camera.position.x -= 10;
        } else if (IsKeyPressed(KEY_UP)) {
            camera.position.y -= 10;
        } else if (IsKeyPressed(KEY_DOWN)) {
            camera.position.y += 10;
        }

        if (player_animations_count > 0) {
            frame = fmodf(frame + GetFrameTime() * 60.0f, (float)player_animations[0].keyframeCount);
            UpdateModelAnimation(player_model, player_animations[0], frame);
        }

        BeginDrawing();
            ClearBackground(SKYBLUE);
            BeginMode3D(camera);
                rlDisableBackfaceCulling();
                DrawModel(player_model, player_position, 10.0f, WHITE);
                rlDrawRenderBatchActive();
                rlEnableBackfaceCulling();
            EndMode3D();
        EndDrawing();
    }

    UnloadModelAnimations(player_animations, player_animations_count);
    UnloadModel(player_model);
    CloseWindow();
}