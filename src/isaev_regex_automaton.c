#include "isaev_regex_automaton.h"
#include <stddef.h>
#include <string.h>

/* Edges in the mechanical Thompson construction for a* b* b b. */
typedef struct IsaevNfaArc {
    int from;
    int to;
    char symbol;
} IsaevNfaArc;

static const IsaevNfaArc isaev_thompson_arcs[] = {
    {0, 1, 'a'}, {1, 2, 0}, {2, 0, 0}, {2, 3, 0},
    {3, 6, 0}, {4, 5, 'b'}, {5, 6, 0}, {6, 4, 0},
    {6, 7, 0}, {7, 8, 0}, {8, 9, 'b'}, {9, 10, 0},
    {10, 11, 'b'}
};

static unsigned long isaev_epsilon_reach(unsigned long set)
{
    int changed;
    size_t index;
    do {
        changed = 0;
        for (index = 0U; index < sizeof(isaev_thompson_arcs) /
                                  sizeof(isaev_thompson_arcs[0]); ++index) {
            const IsaevNfaArc *arc = &isaev_thompson_arcs[index];
            unsigned long from_bit = 1UL << (unsigned int)arc->from;
            unsigned long to_bit = 1UL << (unsigned int)arc->to;
            if ((arc->symbol == 0) && ((set & from_bit) != 0UL) &&
                ((set & to_bit) == 0UL)) {
                set |= to_bit;
                changed = 1;
            }
        }
    } while (changed != 0);
    return set;
}

static unsigned long isaev_follow_symbol(unsigned long set, char symbol)
{
    unsigned long result = 0UL;
    size_t index;
    for (index = 0U; index < sizeof(isaev_thompson_arcs) /
                              sizeof(isaev_thompson_arcs[0]); ++index) {
        const IsaevNfaArc *arc = &isaev_thompson_arcs[index];
        if ((arc->symbol == symbol) &&
            ((set & (1UL << (unsigned int)arc->from)) != 0UL)) {
            result |= 1UL << (unsigned int)arc->to;
        }
    }
    return isaev_epsilon_reach(result);
}

static int isaev_subset_index(IsaevSubsetAutomaton *machine, unsigned long set)
{
    int index;
    for (index = 0; index < machine->subset_count; ++index) {
        if (machine->subsets[index] == set) {
            return index;
        }
    }
    if (machine->subset_count >= ISAEV_DFA_LIMIT) {
        return -1;
    }
    index = machine->subset_count++;
    machine->subsets[index] = set;
    machine->accepting[index] = ((set & (1UL << 11U)) != 0UL) ? 1 : 0;
    return index;
}

static int isaev_same_signature(const IsaevSubsetAutomaton *machine,
                                const int *old_classes, int first, int second)
{
    int symbol;
    if (machine->accepting[first] != machine->accepting[second]) {
        return 0;
    }
    for (symbol = 0; symbol != 2; ++symbol) {
        if (old_classes[machine->next[first][symbol]] !=
            old_classes[machine->next[second][symbol]]) {
            return 0;
        }
    }
    return 1;
}

int isaev_regex_construct(IsaevSubsetAutomaton *machine)
{
    int current;
    int symbol;
    int old_classes[ISAEV_DFA_LIMIT];
    int new_classes[ISAEV_DFA_LIMIT];
    int representatives[ISAEV_DFA_LIMIT];
    int classes;
    int changed;
    int index;
    int klass;

    if (machine == NULL) {
        return -1;
    }
    (void)memset(machine, 0, sizeof(*machine));
    if (isaev_subset_index(machine, isaev_epsilon_reach(1UL << 2U)) < 0) {
        return -1;
    }
    for (current = 0; current < machine->subset_count; ++current) {
        for (symbol = 0; symbol < 2; ++symbol) {
            unsigned long dest = isaev_follow_symbol(machine->subsets[current],
                                                       (symbol == 0) ? 'a' : 'b');
            int target = isaev_subset_index(machine, dest);
            if (target < 0) {
                return -1;
            }
            machine->next[current][symbol] = target;
        }
    }
    for (index = 0; index < machine->subset_count; ++index) {
        old_classes[index] = machine->accepting[index];
    }
    do {
        classes = 0;
        for (index = 0; index < machine->subset_count; ++index) {
            klass = 0;
            while ((klass < classes) &&
                   !isaev_same_signature(machine, old_classes,
                                         index, representatives[klass])) {
                ++klass;
            }
            if (klass == classes) {
                representatives[classes++] = index;
            }
            new_classes[index] = klass;
        }
        changed = 0;
        for (index = 0; index < machine->subset_count; ++index) {
            if (old_classes[index] != new_classes[index]) {
                changed = 1;
            }
            old_classes[index] = new_classes[index];
        }
    } while (changed != 0);
    machine->minimized_count = classes;
    for (index = 0; index < machine->subset_count; ++index) {
        machine->equivalence_class[index] = old_classes[index];
    }
    return 0;
}

int isaev_regex_accept(const IsaevSubsetAutomaton *machine, const char *word)
{
    int state = 0;
    if ((machine == NULL) || (word == NULL) || (machine->subset_count == 0)) {
        return -1;
    }
    while (*word != '\0') {
        int column;
        if ((*word != 'a') && (*word != 'b')) {
            return 0;
        }
        column = (*word == 'a') ? 0 : 1;
        state = machine->next[state][column];
        ++word;
    }
    return machine->accepting[state];
}
