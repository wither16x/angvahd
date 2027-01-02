#pragma once

#define ASSETS_PATH     "assets/"
#define MODELS_PATH     ASSETS_PATH"models/"
#define SHADERS_PATH    ASSETS_PATH"shaders/"
#define TEXTURES_PATH   ASSETS_PATH"textures/"

#define GET_MODEL(name)             MODELS_PATH#name".gltf"
#define GET_VERRTEX_SHADER(name)    SHADERS_PATH#name".vs"
#define GET_FRAGMENT_SHADER(name)   SHADERS_PATH#name".fs"
#define GET_TEXTURE(name)           TEXTURES_PATH#name".png"