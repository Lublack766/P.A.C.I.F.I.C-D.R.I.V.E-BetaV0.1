#ifndef DRIVE_WORLD_H
#define DRIVE_WORLD_H

typedef struct World {
    float road_length;
    float weather;
    float cloud_cover;
    float sun_angle;
    float moon_visibility;
    unsigned int seed;
} World;

void world_init(World *world);
void world_update(World *world, float distance, float dt);

#endif
