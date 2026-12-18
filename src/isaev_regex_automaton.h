/** @file isaev_regex_automaton.h
 *  Thompson NFA, subset construction, and partition refinement for a*b*bb.
 */
#ifndef ISAEV_REGEX_AUTOMATON_H
#define ISAEV_REGEX_AUTOMATON_H

#define ISAEV_NFA_STATES 12
#define ISAEV_DFA_LIMIT 32

typedef struct IsaevSubsetAutomaton {
    unsigned long subsets[ISAEV_DFA_LIMIT];
    int next[ISAEV_DFA_LIMIT][2];
    int accepting[ISAEV_DFA_LIMIT];
    int equivalence_class[ISAEV_DFA_LIMIT];
    int subset_count;
    int minimized_count;
} IsaevSubsetAutomaton;

/** Construct the NFA for a*b*bb and both deterministic quotients. */
int isaev_regex_construct(IsaevSubsetAutomaton *machine);
/** Check whole word, accepting exactly the language a*b*bb. */
int isaev_regex_accept(const IsaevSubsetAutomaton *machine, const char *word);
#endif
