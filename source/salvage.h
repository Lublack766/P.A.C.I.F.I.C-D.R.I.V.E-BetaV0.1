#ifndef DRIVE_SALVAGE_H
#define DRIVE_SALVAGE_H
typedef struct SalvageNode { float distance; int amount; int collected; } SalvageNode;
void salvage_init(SalvageNode *node, float distance, int amount);
int salvage_try_collect(SalvageNode *node, float vehicle_distance);
#endif
