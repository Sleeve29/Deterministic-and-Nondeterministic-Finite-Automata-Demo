#include "State.h"
#include "IntHashSet.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

State new_state(int index) {
    State this = (State)malloc(sizeof(struct State));

    /*
    if (strcmp(c, "") != 0) { // double check
        for (int i = 0; c[i] != '\0'; i++) {
            state_addChar(this, c[i]);
        }
    }
    else state_addChar(this, (char)0); */

    this->states = new_IntHashSet(128);
    this->accept = false;
    this->index = index;
    return this;
}

void state_addChar(State this, char c) {
    IntHashSet_insert(this->states, (int) c);
    state_updateID(this);
}

void state_updateID(State this) {
    int sum = 0;
    IntHashSetIterator iter = IntHashSet_iterator(this->states);
    while (IntHashSetIterator_hasNext(iter)) {
        int cur = IntHashSetIterator_next(iter);
        sum += cur;
    }

    this->index = sum;
}

void addChars(State this, char* c) {
    for (int i = 0; c[i] != '\0'; i++) {
            IntHashSet_insert(this->states, (int) c[i]);

    }
}


