#include "menu.h"
void menu_init(MenuVisual *menu) { menu->animation_phase = 0.0f; menu->selected = 0; menu->show_beta_notice = 1; }
void menu_update(MenuVisual *menu, float dt) { menu->animation_phase += dt * 0.35f; if (menu->animation_phase >= 1.0f) menu->animation_phase -= 1.0f; }
