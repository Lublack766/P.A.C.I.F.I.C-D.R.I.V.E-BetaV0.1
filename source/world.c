#include "world.h"

void world_init(World *world)
{
    world->road_length = 2400.0f;
    world->weather = 0.12f;
    world->cloud_cover = 0.28f;
    world->sun_angle = 0.42f;
    world->moon_visibility = 0.0f;
    world->seed = 0x50414349u;
}

void world_update(World *world, float distance, float dt)
{
    world->sun_angle += dt * 0.0015f;
    if (world->sun_angle >= 1.0f) world->sun_angle -= 1.0f;
    world->moon_visibility = world->sun_angle > 0.55f ?
        (world->sun_angle - 0.55f) / 0.45f : 0.0f;
    world->cloud_cover += (distance > 1000.0f ? 0.0001f : -0.0001f) * dt;
    if (world->cloud_cover < 0.10f) world->cloud_cover = 0.10f;
    if (world->cloud_cover > 0.85f) world->cloud_cover = 0.85f;
    world->weather += (world->cloud_cover - world->weather) * dt * 0.02f;
}
