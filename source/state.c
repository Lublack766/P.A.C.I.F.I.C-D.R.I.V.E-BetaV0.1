#include "state.h"

void state_init(StateMachine *machine)
{
    machine->current = STATE_TITLE;
    machine->requested = STATE_TITLE;
}

void state_request(StateMachine *machine, GameState state)
{
    machine->requested = state;
}

void state_apply(StateMachine *machine)
{
    machine->current = machine->requested;
}
