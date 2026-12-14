#ifndef DRIVE_GARAGE_H
#define DRIVE_GARAGE_H

typedef struct Garage {
    int scrap;
    int fuel_cells;
    int repair_kits;
    int engine_level;
    int battery_level;
    int suspension_level;
} Garage;

void garage_init(Garage *garage);
int garage_upgrade_engine(Garage *garage);
int garage_upgrade_battery(Garage *garage);
int garage_upgrade_suspension(Garage *garage);

#endif
