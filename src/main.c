#include "raylib.h"

int main()
{
    InitWindow(800, 600, "The Doomed Kingdom");

    while (!WindowShouldClose()) {
        BeginDrawing();
            ClearBackground(WHITE);
        EndDrawing();
    }

    CloseWindow();
}