#ifndef DRIVE_CAMERA_H
#define DRIVE_CAMERA_H

typedef struct Camera {
    float x;
    float y;
    float z;
    float pitch;
    float yaw;
    float roll;
    float shake;
} Camera;

void camera_init(Camera *camera);
void camera_update(Camera *camera, float speed, float steering, float anomaly_intensity, float dt);

#endif
