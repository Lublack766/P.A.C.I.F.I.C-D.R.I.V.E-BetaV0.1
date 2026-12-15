#ifndef DRIVE_RENDER_H
#define DRIVE_RENDER_H
#include "camera.h"
#include "world.h"
#include "hud.h"
typedef struct RenderFrame {
    Camera camera;
    float sun_angle;
    float cloud_cover;
    float moon_visibility;
    float anomaly_glow;
    float reflection_strength;
    HudData hud;
} RenderFrame;
void render_build_frame(RenderFrame *frame, const Camera *camera, const World *world, const HudData *hud, float anomaly_glow);
unsigned int render_clear_color(const RenderFrame *frame);
#endif
