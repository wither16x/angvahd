#pragma once

#include "raylib.h"

struct crosshair {
    Texture2D texture;
    Vector2 position;
};

struct crosshair *load_crosshair(const char *texture_path, Vector2 pos);
void unload_crosshair(struct crosshair *crosshair);

void draw_crosshair(struct crosshair *crosshair);