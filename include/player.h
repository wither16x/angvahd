#pragma once

#include "raylib.h"
#include "space.h"

enum player_animation {
    PLAYER_ANIM_WALK,
    PLAYER_ANIM_JUMP
};

struct player {
    Model model;
    Vector3 pos;
    float angle;
    BoundingBox box;
    float scale;

    float velocity_y;
    bool is_on_ground;

    int animation_count;
    enum player_animation curr_animation;
    ModelAnimation *animations;
};

[[nodiscard]] struct player *load_player(const char *model_path);
void unload_player(struct player *player);

void update_player_animation(struct player *player, float *frame, float dt);

void move_player(struct player *player, enum direction direction, Vector3 forward,
    Vector3 right, float dt);

void draw_player(struct player *player);