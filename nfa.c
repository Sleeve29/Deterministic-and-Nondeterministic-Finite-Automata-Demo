#include "nfa.h"
#include "LinkedList.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include "dfa.h"
#include "State.h"

struct NFA {
    int nstates;
    int initState;
    LinkedList acceptStates;
    IntHashSet** transitionTable;
    
    IntHashSet curStates;
};
NFA new_NFA(int nstates) {
    NFA this = (NFA)malloc(sizeof(struct NFA));
    this->acceptStates = new_LinkedList();

    if (this == NULL){
        return NULL;
    }
    this->initState = 0;

    this->transitionTable = (IntHashSet**)calloc(128, sizeof(IntHashSet**));
    for (int i = 0; i < 128; i++) {
        this->transitionTable[i] = (IntHashSet*)calloc(128, sizeof(IntHashSet*));
        for (int j = 0; j < 128; j++) {
            this->transitionTable[i][j] = new_IntHashSet(128);
        }
    }
    this->nstates = nstates; 
    this->curStates = new_IntHashSet(128);
    IntHashSet_insert(this->curStates, this->initState);
    return this;
}

void NFA_free(NFA nfa){
    free(nfa->acceptStates);
    free(nfa->transitionTable);
    free(nfa);
}

int NFA_get_size(NFA nfa){
    return nfa->nstates;
}

IntHashSet NFA_get_transitions(NFA nfa, int state, char sym){
    return nfa->transitionTable[state][(int)sym];
}

void NFA_add_transition(NFA nfa, int src, char sym, int dst){
    IntHashSet_insert(nfa->transitionTable[src][(int)sym], dst);
}

void NFA_add_transition_str(NFA nfa, int src, char *str, int dst){
    for (int i = 0; i < strlen(str); i++) {
        IntHashSet_insert(nfa->transitionTable[src][(int)str[i]], dst);
    }
}

void NFA_add_transition_all(NFA nfa, int src, int dst){
    for (int i = 0; i < 128; i++) {
        IntHashSet_insert(nfa->transitionTable[src][i], dst);
    }
}

void NFA_set_accepting(NFA nfa, int state, bool value){
    if (value && !LinkedList_contains(nfa->acceptStates, (void*)&state)) {
        LinkedList_add_at_end(nfa->acceptStates, (void*)&state);
        printf("added %d to linkedList\n", state);
    }
    else {
        LinkedList_remove(nfa->acceptStates, (void*)&state);
    }
}

bool NFA_get_accepting(NFA nfa, int state){
    return LinkedList_contains(nfa->acceptStates, (void*)(intptr_t)state);
}

bool NFA_execute(NFA nfa, char *input){
    nfa->curStates = new_IntHashSet(128); // keep track of all states possible
    IntHashSet_insert(nfa->curStates, nfa->initState); 

    for (int i = 0; i < strlen(input); i++) { // iterate through each char
        IntHashSetIterator curState_iter = IntHashSet_iterator(nfa->curStates); // iterate through each state in curStates
        IntHashSet newCurStates = new_IntHashSet(128);

        while (IntHashSetIterator_hasNext(curState_iter)) {
            int next = IntHashSetIterator_next(curState_iter); // next state in curStates
            IntHashSetIterator iter2 = IntHashSet_iterator(nfa->transitionTable[next][(int)input[i]]); // iterate through each state in the state 'next' with the current input 'input[i]'

            while (IntHashSetIterator_hasNext(iter2)) {
                int next2 = IntHashSetIterator_next(iter2);
                IntHashSet_insert(newCurStates, next2); // add state to curState
            }

        }
        nfa->curStates = newCurStates;
    }
    
    IntHashSetIterator curIterator = IntHashSet_iterator(nfa->curStates);
    while (IntHashSetIterator_hasNext(curIterator)) {
        int next = IntHashSetIterator_next(curIterator);
        if (NFA_get_accepting(nfa, next)) {
            return true;
        }
    }

    return false;
}

void NFA_repl(NFA nfa) {
    char input[100];

    do {

        printf("Enter an input(\"quit\" to quit):");
        fgets(input, sizeof(input), stdin);

        if (strcmp(input, "quit") == 0) break;

        else {
            if (strlen(input) > 0 && input[strlen(input)-1] == '\n') {
                input[strlen(input) - 1] = '\0';
            }

            printf(NFA_execute(nfa, input) ? "true\n" : "false\n");
        }
       
    } while (strcmp(input,"quit") != 0);
}

NFA NFA_for_endInKED() {
    NFA this = new_NFA(4);
    this->initState = 0;
    LinkedList_add_at_end(this->acceptStates, (void* )3);

    NFA_add_transition_all(this, 0, 0);
    NFA_add_transition_all(this, 1, 0);
    NFA_add_transition_all(this, 2, 0);
    NFA_add_transition_all(this, 3, 0);

    NFA_add_transition(this, 0, (int)'k', 1);
    NFA_add_transition(this, 1, (int)'e', 2);
    NFA_add_transition(this, 2, (int)'d', 3);
    return this;
}

NFA NFA_for_containsATH() {
    NFA this = new_NFA(4);
    this->initState = 0;
    LinkedList_add_at_end(this->acceptStates, (void* )3);
    NFA_add_transition_all(this, 0, 0);
    NFA_add_transition_all(this, 1, 0);
    NFA_add_transition_all(this, 2, 0);
    NFA_add_transition_all(this, 3, 3);

    NFA_add_transition(this, 0, (int)'a', 1);
    NFA_add_transition(this, 1, (int)'t', 2);
    NFA_add_transition(this, 2, (int)'h', 3);

    return this;
}

NFA NFA_for_NOT_ConferenceAnagram() {
    NFA this = new_NFA(14);

    NFA_add_transition_all(this, 0, 0);

    NFA_add_transition(this, 0, (int)'o', 1);
    NFA_add_transition_all(this, 1, 1);
    NFA_add_transition(this, 1, (int)'o', 2); // accept

    NFA_add_transition(this, 0, (int)'f', 3);
    NFA_add_transition_all(this, 3, 3);
    NFA_add_transition(this, 3, (int)'f', 4); // accept

    NFA_add_transition(this, 0, (int)'r', 5);
    NFA_add_transition_all(this, 5, 5);
    NFA_add_transition(this, 5, (int)'r', 6); // accept

    NFA_add_transition(this, 0, (int)'c', 7);
    NFA_add_transition_all(this, 7, 7);
    NFA_add_transition(this, 7, (int)'c', 8);
    NFA_add_transition_all(this, 8, 8);
    NFA_add_transition(this, 8, (int)'c', 9); // accept

    NFA_add_transition(this, 0, (int)'n', 10);
    NFA_add_transition_all(this, 10, 10);
    NFA_add_transition(this, 10, (int)'n', 11);
    NFA_add_transition_all(this, 11, 11);
    NFA_add_transition(this, 11, (int)'n', 12); // accept

    NFA_add_transition(this, 0, (int)'e', 13);
    NFA_add_transition_all(this, 13, 13);
    NFA_add_transition(this, 13, (int)'e', 14);
    NFA_add_transition_all(this, 14, 14);
    NFA_add_transition(this, 14, (int)'e', 15);
    NFA_add_transition_all(this, 15, 15);
    NFA_add_transition(this, 15, (int)'e', 16); // accept

    LinkedList_add_at_end(this->acceptStates, (void* )2);
    LinkedList_add_at_end(this->acceptStates, (void* )4);
    LinkedList_add_at_end(this->acceptStates, (void* )6);
    LinkedList_add_at_end(this->acceptStates, (void* )9);
    LinkedList_add_at_end(this->acceptStates, (void* )12);
    LinkedList_add_at_end(this->acceptStates, (void* )16);

    return this;
}

DFA NFA_to_DFA(NFA nfa) {
    int counter = 0;
    DFA dfa = new_DFA(1000);
    LinkedList all_states = new_LinkedList(); // keep track of all DFA states created 

    int initState = nfa->initState; // start on the initial state
    IntHashSet_insert(dfa->initState->states, initState); // add the nfa init state to the dfa init state's set of states

    LinkedList_add_at_end(all_states, dfa->initState);
    IntHashSet states = new_IntHashSet(128); // each unique set of states that can be transitioned to in the nfa becomes a new state in the dfa

    // iterate through all DFA states
    LinkedListIterator DFA_state_iter = LinkedList_iterator(all_states);
    State DFA_state;
    while (LinkedListIterator_hasNext(DFA_state_iter)) {
        DFA_state = (State) LinkedListIterator_next(DFA_state_iter);
        counter++; 

        for (int i = 0; i < 128; i++) { // start with the DFA state, and check where every input transitions to

            // for every char check all nfa states in the dfa state
            IntHashSetIterator NFA_state_iter = IntHashSet_iterator(DFA_state->states);

            while (IntHashSetIterator_hasNext(NFA_state_iter)) {
                int cur_state_NFA = IntHashSetIterator_next(NFA_state_iter);
                // for every nfa 
                IntHashSetIterator transitionIter = IntHashSet_iterator(nfa->transitionTable[cur_state_NFA][i]);
                while (IntHashSetIterator_hasNext(transitionIter)) { // iterate thru all transition states for each input
                    int next_transition_state = IntHashSetIterator_next(transitionIter);
                    IntHashSet_insert(states, next_transition_state);
                }

            }

            // check all DFA state sets to see if there is already an equivalent one to states

            LinkedListIterator DFA_state_iter_2 = LinkedList_iterator(all_states);
            bool exist = false;
            while (LinkedListIterator_hasNext(DFA_state_iter_2)) {
                State check = LinkedListIterator_next(DFA_state_iter_2);
                // check equivalence
                if (IntHashSet_equals(check->states, states)) {
                    DFA_set_transition(dfa, DFA_state->index, (char)i, check);
                    exist = true;
                    states = new_IntHashSet(128);
                }
            }
            // make a new State and add it to all_states
            if (! exist) {
                State next_state = new_state(dfa->stateIndex++);
                next_state->states = states;
                DFA_set_transition(dfa, DFA_state->index, (char)i, next_state);

                IntHashSetIterator accept_iter = IntHashSet_iterator(states);
                while (IntHashSetIterator_hasNext(accept_iter)) {
                    int s = IntHashSetIterator_next(accept_iter);

                    if (LinkedList_contains(nfa->acceptStates, (void*)(intptr_t)s) ) {
                        next_state->accept = true;
                        LinkedList_add_at_end(dfa->acceptStates, next_state);
                    }
                }

                LinkedList_add_at_end(all_states, next_state);
                LinkedList_add_at_end(dfa->allStates, next_state);
                // make new iterator over updated LinkedList
                LinkedListIterator newIter = LinkedList_iterator(all_states);
                for (int i = 0; i < counter; i++) LinkedListIterator_next(newIter);

                DFA_state_iter = newIter;
                states = new_IntHashSet(128);

               
            }
        }
    }
    return dfa;   
}