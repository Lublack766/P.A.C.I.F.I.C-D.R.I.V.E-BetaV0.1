#include "vehicle.h"

static float clampf(float value, float low, float high)
{
    if (value < low) return low;
    if (value > high) return high;
    return value;
}

void vehicle_apply_damage(Vehicle *vehicle, float engine_damage, float body_damage)
{
    vehicle->engine_health = clampf(vehicle->engine_health - engine_damage, 0.0f, 1.0f);
    vehicle->body_health = clampf(vehicle->body_health - body_damage, 0.0f, 1.0f);
}

void vehicle_init(Vehicle *vehicle)
{
    vehicle->speed = 0.0f;
    vehicle->steering = 0.0f;
    vehicle->fuel = 1.0f;
    vehicle->battery = 1.0f;
    vehicle->engine_health = 1.0f;
    vehicle->body_health = 1.0f;
    vehicle->distance = 0.0f;
    vehicle->traction = 1.0f;
    vehicle->suspension = 1.0f;
    vehicle->wheel_slip = 0.0f;
    vehicle->impact_damage = 0.0f;
}

void vehicle_update(Vehicle *vehicle, const VehicleInput *input, float dt)
{
    float engine_force = input->throttle * 22.0f * vehicle->engine_health;
    float braking = input->brake * 35.0f;
    float drag = 3.0f + vehicle->speed * 0.035f;

    vehicle->speed += (engine_force - braking - drag) * dt;
    vehicle->speed = clampf(vehicle->speed, 0.0f, 48.0f);
    vehicle->steering += (input->steering - vehicle->steering) * dt * 8.0f;
    vehicle->wheel_slip = clampf((vehicle->speed * 0.018f * input->steering) /
                                 (vehicle->traction + 0.01f), -1.0f, 1.0f);
    vehicle->impact_damage = clampf(vehicle->wheel_slip * vehicle->wheel_slip *
                                     dt * 0.002f, 0.0f, 0.01f);
    vehicle_apply_damage(vehicle, 0.0f, vehicle->impact_damage);
    vehicle->distance += vehicle->speed * dt;

    if (input->throttle > 0.01f) {
        vehicle->fuel = clampf(vehicle->fuel - dt * 0.0025f * input->throttle, 0.0f, 1.0f);
    }
    if (input->repair && vehicle->speed < 0.5f) {
        vehicle->engine_health = clampf(vehicle->engine_health + dt * 0.04f, 0.0f, 1.0f);
        vehicle->body_health = clampf(vehicle->body_health + dt * 0.02f, 0.0f, 1.0f);
        vehicle->battery = clampf(vehicle->battery - dt * 0.01f, 0.0f, 1.0f);
    }
}
