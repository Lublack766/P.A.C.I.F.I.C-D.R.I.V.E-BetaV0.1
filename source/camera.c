#include <math.h>
#include "camera.h"

void camera_init(Camera *camera)
{
    camera->x = 0.0f;
    camera->y = 1.25f;
    camera->z = 0.0f;
    camera->pitch = 0.0f;
    camera->yaw = 0.0f;
    camera->roll = 0.0f;
    camera->shake = 0.0f;
}

void camera_update(Camera *camera, float speed, float steering, float anomaly_intensity, float dt)
{
    float speed_ratio = speed / 48.0f;
    float target_roll = steering * 0.045f;
    float vibration = speed_ratio * 0.008f + anomaly_intensity * 0.02f;

    camera->roll += (target_roll - camera->roll) * dt * 7.0f;
    camera->shake += dt * (2.0f + speed_ratio * 12.0f + anomaly_intensity * 16.0f);
    camera->y = 1.25f + sinf(camera->shake) * vibration;
    camera->pitch = cosf(camera->shake * 0.71f) * vibration * 0.6f;
    camera->yaw = steering * 0.02f;
}
