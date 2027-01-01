#include "crosshair.h"
#include <stdlib.h>

struct crosshair *load_crosshair(const char *texture_path, Vector2 pos)
{
    struct crosshair *crosshair = malloc(sizeof(*crosshair));

    crosshair->texture = LoadTexture(texture_path);
    crosshair->position = pos;

    return crosshair;
}

void unload_crosshair(struct crosshair *crosshair)
{
    UnloadTexture(crosshair->texture);
    free(crosshair);
    crosshair = nullptr;
}

void draw_crosshair(struct crosshair *crosshair)
{
    DrawTextureV(crosshair->texture, crosshair->position, WHITE);
}

Ray throw_ray_from_crosshair(struct crosshair *crosshair, struct camera *camera)
{
    return GetScreenToWorldRay(crosshair->position, camera->info);
}