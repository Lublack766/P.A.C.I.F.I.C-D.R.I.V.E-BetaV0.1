#include "garage.h"

static int upgrade(int *scrap, int *level, int price)
{
    if (*scrap < price || *level >= 3) return 0;
    *scrap -= price;
    (*level)++;
    return 1;
}

void garage_init(Garage *garage)
{
    garage->scrap = 0;
    garage->fuel_cells = 0;
    garage->repair_kits = 0;
    garage->engine_level = 0;
    garage->battery_level = 0;
    garage->suspension_level = 0;
}

int garage_upgrade_engine(Garage *garage)
{
    return upgrade(&garage->scrap, &garage->engine_level, 20 + garage->engine_level * 15);
}

int garage_upgrade_battery(Garage *garage)
{
    return upgrade(&garage->scrap, &garage->battery_level, 18 + garage->battery_level * 12);
}

int garage_upgrade_suspension(Garage *garage)
{
    return upgrade(&garage->scrap, &garage->suspension_level, 24 + garage->suspension_level * 16);
}
