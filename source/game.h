#ifndef DRIVE_GAME_H
#define DRIVE_GAME_H

#include "vehicle.h"
#include "anomaly.h"
#include "state.h"
#include "garage.h"
#include "world.h"
#include "mission.h"
#include "camera.h"
#include "hud.h"
#include "salvage.h"
#include "render.h"
#include "menu.h"
#include "update.h"

typedef struct DriveGame {
    Vehicle vehicle;
    AnomalyField anomaly;
    StateMachine state;
    Garage garage;
    World world;
    Mission mission;
    Camera camera;
    HudData hud;
    SalvageNode salvage[3];
    RenderFrame render_frame;
    MenuVisual menu;
    UpdateService update;
    float time_of_day;
    unsigned long frame;
} DriveGame;

void game_init(DriveGame *game);
void game_update(DriveGame *game, const VehicleInput *input, float dt);

#endif
