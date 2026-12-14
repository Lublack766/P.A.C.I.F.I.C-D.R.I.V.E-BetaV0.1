#include "game.h"

void game_init(DriveGame *game)
{
    vehicle_init(&game->vehicle);
    anomaly_init(&game->anomaly);
    state_init(&game->state);
    garage_init(&game->garage);
    world_init(&game->world);
    mission_init(&game->mission);
    camera_init(&game->camera);
    game->time_of_day = 0.38f;
    game->frame = 0;
}

void game_update(DriveGame *game, const VehicleInput *input, float dt)
{
    vehicle_update(&game->vehicle, input, dt);
    anomaly_update(&game->anomaly, game->vehicle.distance, dt);
    world_update(&game->world, game->vehicle.distance, dt);
    mission_update(&game->mission, game->vehicle.distance, game->vehicle.body_health);
    camera_update(&game->camera, game->vehicle.speed, game->vehicle.steering,
                  game->anomaly.intensity, dt);
    hud_update(&game->hud, game->vehicle.speed, game->vehicle.fuel,
               game->vehicle.engine_health, game->vehicle.body_health,
               game->anomaly.intensity, game->mission.status,
               game->garage.scrap);
    game->time_of_day += dt * 0.002f;
    if (game->time_of_day >= 1.0f) game->time_of_day -= 1.0f;
    game->frame++;
}
