#ifndef DRIVE_HUD_H
#define DRIVE_HUD_H

typedef struct HudData {
    float speed;
    float fuel;
    float engine_health;
    float body_health;
    float anomaly_intensity;
    int mission_status;
    int scrap;
} HudData;

void hud_update(HudData *hud, float speed, float fuel, float engine_health,
                float body_health, float anomaly_intensity, int mission_status,
                int scrap);

#endif
