#ifndef DRIVE_MENU_H
#define DRIVE_MENU_H
typedef struct MenuVisual { float animation_phase; int selected; int show_beta_notice; } MenuVisual;
void menu_init(MenuVisual *menu);
void menu_update(MenuVisual *menu, float dt);
#endif
