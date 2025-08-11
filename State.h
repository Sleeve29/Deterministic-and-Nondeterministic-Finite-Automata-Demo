#include "IntHashSet.h"
#include <stdlib.h>

#ifndef STATE_H
#define STATE_H

typedef struct State *State;
struct State {
    IntHashSet states;
    bool accept;
    int index;
};

extern State new_state(int index);

extern void state_addChar(State this, char c);

extern void state_updateID(State this);

extern void addChars(State this, char* c);

#endif