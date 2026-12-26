#pragma once

#include "raylib.h"

/*
    We use a skybox to represent the sky.
*/
struct sky {
    Mesh mesh;
    Model model;
    Shader cubemap_shader;
};

[[nodiscard]]
struct sky *load_sky(const char *vs_path, const char *fs_path, const char *panorama_path,
    const char *cubemap_vs_path, const char *cubemap_fs_path);
void unload_sky(struct sky *sky);

void draw_sky(struct sky *sky);