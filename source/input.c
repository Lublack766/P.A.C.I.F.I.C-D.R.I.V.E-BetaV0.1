#include <io/pad.h>
#include "input.h"

static padInfo padinfo;
static padData paddata;
static unsigned int previous_buttons;

static float axis(unsigned int value)
{
    float result = ((float)value - 128.0f) / 127.0f;
    if (result < -1.0f) result = -1.0f;
    if (result > 1.0f) result = 1.0f;
    return result;
}

void input_init(void)
{
    ioPadInit(2);
}

void input_shutdown(void)
{
    ioPadEnd();
}

void input_poll(VehicleInput *input)
{
    input->throttle = 0.0f;
    input->brake = 0.0f;
    input->steering = 0.0f;
    input->repair = 0;
    input->menu_up = 0;
    input->menu_down = 0;
    input->menu_select = 0;
    input->menu_back = 0;

    ioPadGetInfo(&padinfo);
    if (!padinfo.status[0] || ioPadGetData(0, &paddata) != 0) return;

    input->steering = axis(paddata.ANA_L_H);
    input->throttle = -axis(paddata.ANA_L_V);
    if (input->throttle < 0.0f) input->throttle = 0.0f;
    if (paddata.BTN_CROSS) input->throttle = 1.0f;
    if (paddata.BTN_SQUARE) input->brake = 1.0f;
    if (paddata.BTN_TRIANGLE) input->repair = 1;
    {
        unsigned int buttons = paddata.BTN_UP | (paddata.BTN_DOWN << 1) |
            (paddata.BTN_CROSS << 2) | (paddata.BTN_CIRCLE << 3);
        unsigned int pressed = buttons & ~previous_buttons;
        input->menu_up = (pressed & 1u) != 0;
        input->menu_down = (pressed & 2u) != 0;
        input->menu_select = (pressed & 4u) != 0;
        input->menu_back = (pressed & 8u) != 0;
        previous_buttons = buttons;
    }
}
