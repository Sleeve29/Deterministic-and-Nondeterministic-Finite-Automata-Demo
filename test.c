#include "dfa.h"
#include "nfa.h"
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char * argv[]) {
    
    printf("Testing DFA that recognizes exactly \"dfa\"\n");
    DFA dfa_dfa = DFA_for_dfa();
    DFA_repl(dfa_dfa);

    printf("Testing DFA that recognizes any string that starts with \"cat\"\n");
    DFA dfa_cat = dfa_for_startWithCat();
    DFA_repl(dfa_cat);
    
    printf("Testing DFA that recognizes any string with exactly two 2's \n");
    DFA dfa_two2s = dfa_for_exactlyTwo2s();
    DFA_repl(dfa_two2s);

    printf("Testing DFA that recognizes any string with an even number of zeros and an odd number of ones\n");
    DFA dfa_even0Odd1 = dfa_for_even0andOdd1();
    DFA_repl(dfa_even0Odd1);

    printf("Testing NFA that recognizes any string that ends in \"ked\"\n"); 
    NFA nfa_KED = NFA_for_endInKED(); 
    NFA_repl(nfa_KED);
    
    printf("Testing NFA that recognizes any string that contains\"ath\"\n"); 
    NFA nfa_ATH = NFA_for_containsATH();
    NFA_repl(nfa_ATH);
    
    
    printf("Testing NFA that recognizes any string that is not a partial anagram of \"conference\"\n");
    NFA nfa_conference = NFA_for_NOT_ConferenceAnagram();
    NFA_repl(nfa_conference);
    
    

   printf("\nTesting conversion from NFA to DFA\n\n");
   DFA dfa_KED = NFA_to_DFA(nfa_KED);
   printf("NFA that recognizes strings ending in \"ked\" is now a DFA\n");
   printf("total states: %d\n", DFA_get_total(dfa_KED));
   DFA_repl(dfa_KED);

    printf("\nNFA that recognizes strings containing \"ath\"\n");
    DFA dfa_ATH = NFA_to_DFA(nfa_ATH);
    printf("total states: %d\n", DFA_get_total(dfa_ATH));

    DFA_repl(dfa_ATH);

}
