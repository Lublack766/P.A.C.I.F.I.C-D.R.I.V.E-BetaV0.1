#include "salvage.h"
void salvage_init(SalvageNode *node, float distance, int amount) { node->distance = distance; node->amount = amount; node->collected = 0; }
int salvage_try_collect(SalvageNode *node, float vehicle_distance) {
    float delta = node->distance - vehicle_distance;
    if (!node->collected && delta > -8.0f && delta < 8.0f) { node->collected = 1; return node->amount; }
    return 0;
}
