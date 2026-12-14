#ifndef DRIVE_INPUT_H
#define DRIVE_INPUT_H

#include "vehicle.h"

void input_init(void);
void input_shutdown(void);
void input_poll(VehicleInput *input);

#endif
