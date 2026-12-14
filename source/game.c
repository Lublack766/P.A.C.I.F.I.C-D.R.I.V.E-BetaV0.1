#include "game.h"

void game_init(DriveGame *game)
{
    vehicle_init(&game->vehicle);
    anomaly_init(&game->anomaly);
    state_init(&game->state);
    garage_init(&game->garage);
    world_init(&game->world);
    game->time_of_day = 0.38f;
    game->frame = 0;
}

void game_update(DriveGame *game, const VehicleInput *input, float dt)
{
    vehicle_update(&game->vehicle, input, dt);
    anomaly_update(&game->anomaly, game->vehicle.distance, dt);
    world_update(&game->world, game->vehicle.distance, dt);
    game->time_of_day += dt * 0.002f;
    if (game->time_of_day >= 1.0f) game->time_of_day -= 1.0f;
    game->frame++;
}
