#ifndef DRIVE_STATE_H
#define DRIVE_STATE_H

typedef enum GameState {
    STATE_TITLE = 0,
    STATE_GARAGE,
    STATE_EXPEDITION,
    STATE_PAUSE
} GameState;

typedef struct StateMachine {
    GameState current;
    GameState requested;
} StateMachine;

void state_init(StateMachine *machine);
void state_request(StateMachine *machine, GameState state);
void state_apply(StateMachine *machine);

#endif
