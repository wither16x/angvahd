#include "phys.h"

void apply_gravity(struct player *player, struct map *map, float dt)
{
    player->velocity_y -= 30.0f * dt;
    player->pos.y += player->velocity_y * dt;

    player->is_on_ground = is_on_ground(map, player->pos);
    if (player->is_on_ground) {
        player->pos.y = get_ground(map, player->pos);
        player->velocity_y = 0.0f;
    }
}