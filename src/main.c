#include "isaev_regex_automaton.h"
#include <stdio.h>
#include <string.h>

int main(int argc, char **argv)
{
    IsaevSubsetAutomaton machine;
    int current;
    if (isaev_regex_construct(&machine) != 0) {
        (void)fputs("Cannot build automaton\n", stderr);
        return 1;
    }
    if ((argc == 2) && (strcmp(argv[1], "--details") == 0)) {
        (void)printf("NFA=%d DFA=%d minimized=%d\n", ISAEV_NFA_STATES,
                     machine.subset_count, machine.minimized_count);
        for (current = 0; current < machine.subset_count; ++current) {
            (void)printf("D%d subset=%lu a=D%d b=D%d final=%d class=%d\n", current,
                         machine.subsets[current], machine.next[current][0],
                         machine.next[current][1], machine.accepting[current],
                         machine.equivalence_class[current]);
        }
        return 0;
    }
    if (argc != 2) {
        (void)fputs("Usage: isaev_regex <word> | --details\n", stderr);
        return 2;
    }
    (void)puts(isaev_regex_accept(&machine, argv[1]) ? "ACCEPT" : "REJECT");
    return 0;
}
