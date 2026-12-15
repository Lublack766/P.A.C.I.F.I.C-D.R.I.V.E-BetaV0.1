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
    menu_init(&game->menu);
    update_init(&game->update, 13);
    salvage_init(&game->salvage[0], 120.0f, 8);
    salvage_init(&game->salvage[1], 330.0f, 14);
    salvage_init(&game->salvage[2], 520.0f, 22);
    game->time_of_day = 0.38f;
    game->frame = 0;
}

void game_update(DriveGame *game, const VehicleInput *input, float dt)
{
    if (game->state.current == STATE_EXPEDITION) {
        vehicle_update(&game->vehicle, input, dt);
        anomaly_update(&game->anomaly, game->vehicle.distance, dt);
    }
    if (game->anomaly.active) {
        vehicle_apply_damage(&game->vehicle, game->anomaly.intensity * dt * 0.012f,
                             game->anomaly.intensity * dt * 0.020f);
    }
    {
        int i;
        for (i = 0; i < 3; i++) {
            game->garage.scrap += salvage_try_collect(&game->salvage[i], game->vehicle.distance);
        }
    }
    world_update(&game->world, game->vehicle.distance, dt);
    mission_update(&game->mission, game->vehicle.distance, game->vehicle.body_health);
    camera_update(&game->camera, game->vehicle.speed, game->vehicle.steering,
                  game->anomaly.intensity, dt);
    hud_update(&game->hud, game->vehicle.speed, game->vehicle.fuel,
               game->vehicle.engine_health, game->vehicle.body_health,
               game->anomaly.intensity, game->mission.status,
               game->garage.scrap);
    render_build_frame(&game->render_frame, &game->camera, &game->world,
                       &game->hud, game->anomaly.intensity);
    menu_update(&game->menu, dt);
    game->time_of_day += dt * 0.002f;
    if (game->time_of_day >= 1.0f) game->time_of_day -= 1.0f;
    game->frame++;
}
