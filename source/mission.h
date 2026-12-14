#ifndef DRIVE_MISSION_H
#define DRIVE_MISSION_H

typedef enum MissionStatus {
    MISSION_READY = 0,
    MISSION_ACTIVE,
    MISSION_COMPLETE,
    MISSION_FAILED
} MissionStatus;

typedef struct Mission {
    MissionStatus status;
    float target_distance;
    float collected_scrap;
    int reward_scrap;
} Mission;

void mission_init(Mission *mission);
void mission_start(Mission *mission);
void mission_update(Mission *mission, float distance, float vehicle_health);

#endif
