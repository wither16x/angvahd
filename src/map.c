#include "map.h"
#include <stdlib.h>

struct map *load_map(const char *heightmap_path, const char *colormap_path)
{
    struct map *map = malloc(sizeof(*map));

    map->image = LoadImage(heightmap_path);
    map->heightmap_texture = LoadTextureFromImage(map->image);
    map->colormap_texture = LoadTexture(colormap_path);
    map->mesh = GenMeshHeightmap(map->image, (Vector3){MAP_WIDTH, MAP_HEIGHT, MAP_DEPTH});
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
    free(map);
    map = nullptr;
}

void draw_map(struct map *map)
{
    DrawModel(map->model, (Vector3){-512.0f, 0.0f, -512.0f}, 1.0f, WHITE);
}

float get_ground(struct map *map, Vector3 pos)
{
    int px = (int)((pos.x + MAP_WIDTH / 2) / MAP_WIDTH * ((float)map->image.width - 1.0f));
    int pz = (int)((pos.z + MAP_DEPTH / 2) / MAP_DEPTH * ((float)map->image.height - 1.0f));
    Color c = GetImageColor(map->image, px, pz);

    return (c.r + c.g + c.b) / 3.0f / 255.0f * MAP_HEIGHT;
}

bool is_on_ground(struct map *map, Vector3 pos)
{
    return pos.y <= get_ground(map, pos);
}