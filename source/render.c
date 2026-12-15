#include "render.h"
#include <math.h>
void render_build_frame(RenderFrame *frame, const Camera *camera, const World *world, const HudData *hud, float anomaly_glow)
{
    frame->camera = *camera;
    frame->sun_angle = world->sun_angle;
    frame->cloud_cover = world->cloud_cover;
    frame->moon_visibility = world->moon_visibility;
    frame->anomaly_glow = anomaly_glow;
    frame->reflection_strength = (0.25f + world->cloud_cover * 0.35f) *
                                 (1.0f - anomaly_glow * 0.25f);
    frame->hud = *hud;
}

unsigned int render_clear_color(const RenderFrame *frame)
{
    float daylight = 0.5f + 0.5f * cosf(frame->sun_angle * 6.2831853f);
    float anomaly = frame->anomaly_glow;
    unsigned int r = (unsigned int)(18.0f + daylight * 70.0f + anomaly * 80.0f);
    unsigned int g = (unsigned int)(26.0f + daylight * 70.0f + anomaly * 18.0f);
    unsigned int b = (unsigned int)(46.0f + daylight * 90.0f + anomaly * 55.0f);
    if (r > 255u) r = 255u;
    if (g > 255u) g = 255u;
    if (b > 255u) b = 255u;
    return (r << 16) | (g << 8) | b;
}
