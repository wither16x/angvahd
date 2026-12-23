#include "raylib.h"

int main()
{
    InitWindow(800, 600, "The Doomed Kingdom");

    Model cube_model = LoadModel("assets/cube.glb");

    Camera camera = {
        .position = {-50.0f, 0.0f, -50.0f},
        .target = {0.0f, 12.0f, 0.0f},
        .up = {0.0f, 1.0f, 0.0f},
        .fovy = 45.0f,
        .projection = CAMERA_FREE
    };

    Vector3 cube_position = {0.0f, 0.0f, 0.0f};

    SetTargetFPS(60);
    while (!WindowShouldClose()) {
        if (IsKeyPressed(KEY_W)) {
            cube_position.z += 1;
        } else if (IsKeyPressed(KEY_S)) {
            cube_position.z -= 1;
        } else if (IsKeyPressed(KEY_A)) {
            cube_position.x -= 1;
        } else if (IsKeyPressed(KEY_D)) {
            cube_position.x += 1;
        } else if (IsKeyPressed(KEY_RIGHT)) {
            camera.position.x += 10;
        } else if (IsKeyPressed(KEY_LEFT)) {
            camera.position.x -= 10;
        } else if (IsKeyPressed(KEY_UP)) {
            camera.position.y -= 10;
        } else if (IsKeyPressed(KEY_DOWN)) {
            camera.position.y += 10;
        }

        BeginDrawing();
            ClearBackground(SKYBLUE);
            BeginMode3D(camera);
                DrawModel(cube_model, cube_position, 10.0f, WHITE);
            EndMode3D();
        EndDrawing();
    }

    UnloadModel(cube_model);
    CloseWindow();
}