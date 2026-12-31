#include "player.h"
#include "raymath.h"
#include "rlgl.h"
#include "disp.h"
#include <stdlib.h>
#include <math.h>

struct player *load_player(const char *model_path)
{
    struct player *player = calloc(1, sizeof(*player));

    player->model = LoadModel(model_path);
    player->pos = (Vector3){0.0f, 0.0f, 0.0f};
    player->angle = 0.0f;
    player->box = GetModelBoundingBox(player->model);
    player->scale = 4.0f / (player->box.max.y - player->box.min.y);

    player->velocity_y = 0.0f;
    player->is_on_ground = false;

    player->animation_count = 0;
    player->curr_animation = PLAYER_ANIM_WALK;
    player->animations = LoadModelAnimations(model_path, &player->animation_count);

    return player;
}

void unload_player(struct player *player)
{
    UnloadModelAnimations(player->animations, player->animation_count);
    UnloadModel(player->model);
    free(player);
    player = nullptr;
}

void update_player_animation(struct player *player, float *frame, float dt)
{
    if (player->animation_count > 0) {
        *frame = fmodf(*frame + dt * FPS, (float)player->animations[0].keyframeCount);
        UpdateModelAnimation(player->model,
            player->animations[(int)player->curr_animation],
            *frame
        );
    }

    if (player->is_on_ground) {
        player->curr_animation = PLAYER_ANIM_WALK;
    }
}

void move_player(struct player *player, enum direction direction, Vector3 forward,
    Vector3 right, float dt)
{
    Vector3 movement = {0};

    switch (direction) {
    case DIRECTION_FORWARD:
        movement = Vector3Add(movement, forward);
        break;
    case DIRECTION_BACKWARD:
        movement = Vector3Subtract(movement, forward);
        break;
    case DIRECTION_RIGHT:
        movement = Vector3Add(movement, right);
        break;
    case DIRECTION_LEFT:
        movement = Vector3Subtract(movement, right);
        break;
    /*
        jump
    */
    case DIRECTION_TOP:
        if (player->is_on_ground) {
            player->curr_animation = PLAYER_ANIM_JUMP;
            player->velocity_y = 12.0f;
        }
        break;
    case DIRECTION_BOTTOM:
        break;
    }

    if (Vector3Length(movement) > 0.1f) {
        movement = Vector3Normalize(movement);
        player->pos = Vector3Add(player->pos, Vector3Scale(movement, 10.0f * dt));
        player->angle = atan2f(-forward.x, -forward.z);
    }
}

void draw_player(struct player *player)
{
    /*
        Backface culling is disabled here because there would be missing faces
        on the player, which is literally the most important model in the game,
        like... the user sees it 99% of the time.
    */
    rlDisableBackfaceCulling();
    DrawModelEx(player->model,
        player->pos,
        (Vector3){0.0f, 1.0f, 0.0f},
        player->angle * RAD2DEG + 90.0f,
        (Vector3){player->scale, player->scale, player->scale},
        WHITE
    );
    rlEnableBackfaceCulling();
}