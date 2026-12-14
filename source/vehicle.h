#ifndef DRIVE_VEHICLE_H
#define DRIVE_VEHICLE_H

typedef struct Vehicle {
    float speed;
    float steering;
    float fuel;
    float battery;
    float engine_health;
    float body_health;
    float distance;
} Vehicle;

typedef struct VehicleInput {
    float throttle;
    float brake;
    float steering;
    int repair;
} VehicleInput;

void vehicle_init(Vehicle *vehicle);
void vehicle_update(Vehicle *vehicle, const VehicleInput *input, float dt);
void vehicle_apply_damage(Vehicle *vehicle, float engine_damage, float body_damage);

#endif
