#include "render.h"
void render_build_frame(RenderFrame *frame, const Camera *camera, const World *world, const HudData *hud, float anomaly_glow)
{
    frame->camera = *camera;
    frame->sun_angle = world->sun_angle;
    frame->cloud_cover = world->cloud_cover;
    frame->moon_visibility = world->moon_visibility;
    frame->anomaly_glow = anomaly_glow;
    frame->hud = *hud;
}
