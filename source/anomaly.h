#ifndef DRIVE_ANOMALY_H
#define DRIVE_ANOMALY_H

typedef struct AnomalyField {
    float distance;
    float intensity;
    float pulse;
    int active;
} AnomalyField;

void anomaly_init(AnomalyField *field);
void anomaly_update(AnomalyField *field, float vehicle_distance, float dt);

#endif
