#include "hud.h"

void hud_update(HudData *hud, float speed, float fuel, float engine_health,
                float body_health, float anomaly_intensity, int mission_status,
                int scrap)
{
    hud->speed = speed;
    hud->fuel = fuel;
    hud->engine_health = engine_health;
    hud->body_health = body_health;
    hud->anomaly_intensity = anomaly_intensity;
    hud->mission_status = mission_status;
    hud->scrap = scrap;
}
