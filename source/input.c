#include <io/pad.h>
#include "input.h"

static padInfo padinfo;
static padData paddata;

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

    ioPadGetInfo(&padinfo);
    if (!padinfo.status[0] || ioPadGetData(0, &paddata) != 0) return;

    input->steering = axis(paddata.ANA_L_H);
    input->throttle = -axis(paddata.ANA_L_V);
    if (input->throttle < 0.0f) input->throttle = 0.0f;
    if (paddata.BTN_CROSS) input->throttle = 1.0f;
    if (paddata.BTN_SQUARE) input->brake = 1.0f;
    if (paddata.BTN_TRIANGLE) input->repair = 1;
}
