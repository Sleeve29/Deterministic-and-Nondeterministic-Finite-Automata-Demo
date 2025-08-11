#include "dfa.h"
#include <stdlib.h>
#include <stdio.h>
#include "LinkedList.h"
#include <string.h>
#include <stdint.h>
#include "State.h"

const int ALL_STATES = 256;
const int ALL_CHARS = 256;



DFA new_DFA(int nstates) {
    DFA this = (DFA)malloc(sizeof(struct DFA));
    this->stateIndex = 0;
    this->deadState = new_state(ALL_STATES-1);
   
    this->acceptStates = new_LinkedList();
    if (this == NULL){
        return NULL;
    }
    this->initState = new_state(this->stateIndex++);
    
    this->transitionTable = (State**)calloc(ALL_STATES, sizeof(State*));
    for (int i = 0; i < ALL_STATES; i++) {
        this->transitionTable[i] = (State*)calloc(ALL_CHARS, sizeof(State));

        for (int j = 0; j < ALL_CHARS; j++) {
            this->transitionTable[i][j] = this->deadState;
        }
    }

    DFA_set_transition_all(this, this->deadState->index, this->deadState);
    this->nstates = nstates; 
    this->curState = this->initState;
    this->allStates = new_LinkedList();
    LinkedList_add_at_end(this->allStates, this->initState);

    return this;
}

void DFA_free(DFA dfa) {
    free(dfa);
    dfa = NULL;
}

int DFA_get_size(DFA dfa) {
    return dfa->nstates;
}

/**
 * Return the state specified by the given DFA's transition function from
 * state src on input symbol sym.
 */
State DFA_get_transition(DFA dfa, int src, char sym) {
    return dfa->transitionTable[src][(int)sym];
}

/**
 * For the given DFA, set the transition from state src on input symbol
 * sym to be the state dst.
 */
void DFA_set_transition(DFA dfa, int src, char sym, State dst) {
    dfa->transitionTable[src][(int)sym] = dst;
}

/**
 * Set the transitions of the given DFA for each symbol in the given str.
 * This is a nice shortcut when you have multiple labels on an edge between
 * two states.
 */
void DFA_set_transition_str(DFA dfa, int src, char *str, State dst) {
    for (int i = 0; i < strlen(str); i++) {
        DFA_set_transition(dfa, src, (int)str[i], dst);
    }
}

/**
 * Set the transitions of the given DFA for all input symbols.
 * Another shortcut method.
 */
void DFA_set_transition_all(DFA dfa, int src, State dst) {
    for (int i = 0; i < 128; i++) {
        dfa->transitionTable[src][i] = dst;
    }
}

/**
 * Set whether the given DFA's state is accepting or not.
 */
void DFA_set_accepting(DFA dfa, State state, bool value) {
    if (value && !LinkedList_contains(dfa->acceptStates, (void*)&state)) {
        LinkedList_add_at_end(dfa->acceptStates, (void*)&state);
    }
    else {
        LinkedList_remove(dfa->acceptStates, (void*)&state);
    }
}

/**
 * Return true if the given DFA's state is an accepting state.
 */
bool DFA_get_accepting(DFA dfa, State state) {
    
    return LinkedList_contains(dfa->acceptStates, (void*)state);
}

/**
 * Run the given DFA on the given input string, and return true if it accepts
 * the input, otherwise false.
 */
bool DFA_execute(DFA dfa, char *input) {
    dfa->curState = dfa->initState;
    //printf("starting on state: %d\n", dfa->curState);
    for (int i = 0; i < strlen(input); i++) {
        dfa->curState = dfa->transitionTable[dfa->curState->index][(int)input[i]];
        //printf("new state: %d\n", dfa->curState);
        if (dfa->curState->index == -1) {
            return false;
        }
    }
    if (DFA_get_accepting(dfa, dfa->curState)) {
        return true;
    }
    return false;
}

/**
 * Print the given DFA to System.out.
 */
void DFA_print(DFA dfa) {
    printf("\nprinting dfa\n");
    LinkedListIterator iter = LinkedList_iterator(dfa->allStates);
    printf("\t\tINPUT\n");
    printf("\t\ta  b  c  d  e  f  g  h  i  j  k  l  m  n  o  p  q  r  s  t  u  v  w  x  y  z\n");
    printf("STATE   ");

    while (LinkedListIterator_hasNext(iter)) {
        State next = LinkedListIterator_next(iter);
        printf("%d\t", next->index);

        for (int i = 97; i < 123; i++) {
            printf("%d  ", dfa->transitionTable[next->index][(int)i]->index);
        }
        printf("\n\t");
    }
}

int DFA_get_total(DFA this) {
    int count = 0;
    LinkedListIterator iter = LinkedList_iterator(this->allStates);
    while (LinkedListIterator_hasNext(iter)) {
        LinkedListIterator_next(iter);
        count++;
    }
    return count;
}

void DFA_repl(DFA dfa) {
    char input[100];

    do {
        //if (input == NULL) printf("String input failed to allocate");

        printf("Enter an input(\"quit\" to quit):");
        fgets(input, sizeof(input), stdin);

        if (strcmp(input, "quit") == 0) break;

        else {
            if (strlen(input) > 0 && input[strlen(input)-1] == '\n') {
                input[strlen(input) - 1] = '\0';
            }

            printf(DFA_execute(dfa, input) ? "true\n" : "false\n");
        }

    } while (strcmp(input,"quit") != 0);
    DFA_free(dfa);
}

DFA DFA_for_dfa() {
    DFA this = new_DFA(4);

    DFA_set_transition_all(this, this->initState->index, this->deadState);
    

    State dState = new_state(this->stateIndex++);
    LinkedList_add_at_end(this->allStates, dState);

    State fState = new_state(this->stateIndex++);
    LinkedList_add_at_end(this->allStates, fState);

    State aState = new_state(this->stateIndex++);
    LinkedList_add_at_end(this->allStates, aState);

    aState->accept = true;
    LinkedList_add_at_end(this->acceptStates, (void* )aState);

    DFA_set_transition_all(this, dState->index, this->deadState);
    DFA_set_transition(this, this->initState->index, 'd', dState);

    DFA_set_transition(this, dState->index, 'f', fState);
    DFA_set_transition_all(this, fState->index, this->deadState);

    DFA_set_transition_all(this, aState->index, this->deadState);
    DFA_set_transition(this, fState->index, 'a', aState);
    DFA_set_transition_all(this, aState->index, this->deadState);
    return this;
}

DFA dfa_for_startWithCat() {
    DFA this = new_DFA(4);

    DFA_set_transition_all(this, this->initState->index, this->deadState);

    State cState = new_state(this->stateIndex++);
    State aState = new_state(this->stateIndex++);
    State tState = new_state(this->stateIndex++);
    tState->accept = true;
    LinkedList_add_at_end(this->acceptStates, (void* )tState);

    DFA_set_transition(this, this->initState->index, 'c', cState);

    DFA_set_transition(this, cState->index, 'a', aState);

    DFA_set_transition(this, aState->index, 't', tState);
    DFA_set_transition_all(this, tState->index, tState);

    return this;
}

DFA dfa_for_exactlyTwo2s() {
    DFA this = new_DFA(4);
   
    State one2State = new_state(this->stateIndex++);
    State two2State = new_state(this->stateIndex++);
    two2State->accept = true;
    LinkedList_add_at_end(this->acceptStates, (void* )two2State);

    DFA_set_transition_all(this, this->initState->index, this->initState);
    DFA_set_transition(this, this->initState->index, '2', one2State);
    DFA_set_transition_all(this, one2State->index, one2State);

    DFA_set_transition(this, one2State->index, '2', two2State);
    DFA_set_transition_all(this, two2State->index, two2State);
    DFA_set_transition(this, two2State->index, '2', this->deadState);
    

    return this;
}

DFA dfa_for_even0andOdd1() {
    DFA this = new_DFA(4);
    
    State EE = new_state(this->stateIndex++);
    State EO = new_state(this->stateIndex++);
    State OO = new_state(this->stateIndex++);
    State OE = new_state(this->stateIndex++);

    this->initState = EE;

    DFA_set_transition_all(this, EE->index, EE);
    DFA_set_transition_all(this, EO->index, EO);
    DFA_set_transition_all(this, OO->index, OO);
    DFA_set_transition_all(this, OE->index, OE);

    DFA_set_transition(this, EE->index, '0', OE);
    DFA_set_transition(this, EE->index, '1', EO);

    DFA_set_transition(this, EO->index, '0', OO);
    DFA_set_transition(this, EO->index, '1', EE);

    DFA_set_transition(this, OO->index, '0', EO);
    DFA_set_transition(this, OO->index, '1', OE);
    
    DFA_set_transition(this, OE->index, '0', EE);
    DFA_set_transition(this, OE->index, '1', OO);

    LinkedList_add_at_end(this->acceptStates, (void* )EO);

    return this;
} 