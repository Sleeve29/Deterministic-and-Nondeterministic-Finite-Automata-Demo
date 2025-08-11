/*
 * File: dfa.h
 * Creator: George Ferguson
 * Created: Thu Sep  1 17:45:52 2016
 */
#include "State.h"
#include "LinkedList.h"
#ifndef _dfa_h
#define _dfa_h

#include <stdbool.h>

/**
 * The data structure used to represent a deterministic finite automaton.
 * @see FOCS Section 10.2
 * Note that YOU must specify this data structure, although you can hide
 * (encapsulate) its implementation behind the declared API functions and
 * only provide a partial declaration in the header file.
 */
typedef struct DFA *DFA;

struct DFA {
    int nstates;
    State initState;
    LinkedList acceptStates;
    State** transitionTable;
    
    State curState;

    State deadState;
    LinkedList allStates;

    int stateIndex; // in the transition table every time a new state is made, its index is assigned the stateIndex.  afterwords the stateIndex is incremented
};
/**
 * Allocate and return a new DFA containing the given number of states.
 */
extern DFA new_DFA(int nstates);

/**
 * Free the given DFA.
 */
extern void DFA_free(DFA dfa);

/**
 * Return the number of states in the given DFA.
 */
extern int DFA_get_size(DFA dfa);

/**
 * Return the state specified by the given DFA's transition function from
 * state src on input symbol sym.
 */

extern State DFA_get_transition(DFA dfa, int src, char sym);
/**
 * For the given DFA, set the transition from state src on input symbol
 * sym to be the state dst.
 */
extern void DFA_set_transition(DFA dfa, int src, char sym, State dst);

/**
 * Set the transitions of the given DFA for each symbol in the given str.
 * This is a nice shortcut when you have multiple labels on an edge between
 * two states.
 */
extern void DFA_set_transition_str(DFA dfa, int src, char *str, State dst);

/**
 * Set the transitions of the given DFA for all input symbols.
 * Another shortcut method.
 */
extern void DFA_set_transition_all(DFA dfa, int src, State dst);

/**
 * Set whether the given DFA's state is accepting or not.
 */
extern void DFA_set_accepting(DFA dfa, State state, bool value);

/**
 * Return true if the given DFA's state is an accepting state.
 */
extern bool DFA_get_accepting(DFA dfa, State state);

/**
 * Run the given DFA on the given input string, and return true if it accepts
 * the input, otherwise false.
 */
extern bool DFA_execute(DFA dfa, char *input);

/**
 * Print the given DFA to System.out.
 */
extern void DFA_print(DFA dfa);


extern DFA DFA_for_dfa();
extern DFA dfa_for_startWithCat();
extern DFA dfa_for_exactlyTwo2s();
extern DFA dfa_for_even0andOdd1();

extern int DFA_get_total(DFA this);

extern void DFA_repl(DFA dfa);

#endif
