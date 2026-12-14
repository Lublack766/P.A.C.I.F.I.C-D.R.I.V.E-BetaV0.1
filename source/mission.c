#include "mission.h"

void mission_init(Mission *mission)
{
    mission->status = MISSION_READY;
    mission->target_distance = 600.0f;
    mission->collected_scrap = 0.0f;
    mission->reward_scrap = 45;
}

void mission_start(Mission *mission)
{
    if (mission->status == MISSION_READY) {
        mission->status = MISSION_ACTIVE;
    }
}

void mission_update(Mission *mission, float distance, float vehicle_health)
{
    if (mission->status != MISSION_ACTIVE) return;
    if (vehicle_health <= 0.0f) {
        mission->status = MISSION_FAILED;
    } else if (distance >= mission->target_distance) {
        mission->status = MISSION_COMPLETE;
        mission->collected_scrap += (float)mission->reward_scrap;
    }
}
