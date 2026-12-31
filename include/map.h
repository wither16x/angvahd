#pragma once

#include "raylib.h"

static constexpr float MAP_HEIGHT = 64.0f;
static constexpr float MAP_WIDTH = 1024.0f;
static constexpr float MAP_DEPTH = 1024.0f;

/*
    The map is represented by a heightmap, which details the relief of the terrain
    in levels of gray, where white is the highest level and black is the lowest.
    To add colors, we use a colormap, which is a layer above the heightmap.
*/
struct map {
    Image image;
    Texture2D heightmap_texture;
    Texture2D colormap_texture;
    Mesh mesh;
    Model model;
};

struct map *load_map(const char *heightmap_path, const char *colormap_path);
void unload_map(struct map *map);

void draw_map(struct map *map);

float get_ground(struct map *map, Vector3 pos);
/*
    Test if POS is on the ground.
*/
bool is_on_ground(struct map *map, Vector3 pos);