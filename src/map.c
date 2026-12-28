#include "map.h"
#include <stdlib.h>

struct map *load_map(const char *heightmap_path, const char *colormap_path)
{
    struct map *map = malloc(sizeof(*map));

    map->image = LoadImage(heightmap_path);
    map->heightmap_texture = LoadTextureFromImage(map->image);
    map->colormap_texture = LoadTexture(colormap_path);
    map->mesh = GenMeshHeightmap(map->image, (Vector3){1024, 64, 1024});
    map->model = LoadModelFromMesh(map->mesh);
    map->model.materials[0].maps[MATERIAL_MAP_DIFFUSE].texture = map->colormap_texture;

    return map;
}

void unload_map(struct map *map)
{
    UnloadImage(map->image);
    UnloadTexture(map->colormap_texture);
    UnloadTexture(map->heightmap_texture);
    UnloadModel(map->model);
}

void draw_map(struct map *map)
{
    DrawModel(map->model, (Vector3){-512, -10, -512}, 1.0f, WHITE);
}