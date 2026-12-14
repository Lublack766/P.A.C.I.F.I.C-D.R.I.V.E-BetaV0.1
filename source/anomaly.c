#include "anomaly.h"

void anomaly_init(AnomalyField *field)
{
    field->distance = 180.0f;
    field->intensity = 0.0f;
    field->pulse = 0.0f;
    field->active = 0;
}

void anomaly_update(AnomalyField *field, float vehicle_distance, float dt)
{
    float remaining = field->distance - vehicle_distance;
    if (remaining < 0.0f) remaining = 0.0f;

    field->active = remaining < 55.0f;
    if (field->active) {
        field->intensity = 1.0f - remaining / 55.0f;
        field->pulse += dt * (2.0f + field->intensity * 8.0f);
        if (field->pulse > 6.2831853f) field->pulse -= 6.2831853f;
    } else {
        field->intensity *= 0.96f;
    }
}
