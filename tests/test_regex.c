#include "isaev_regex_automaton.h"
#ifdef NDEBUG
#undef NDEBUG
#endif
#include <assert.h>
#include <stdio.h>

static int isaev_expected_word(const char *text)
{
    int phase = 0;
    int b_count = 0;
    while (*text != '\0') {
        if (*text == 'a') {
            if (phase != 0) {
                return 0;
            }
        } else if (*text == 'b') {
            phase = 1;
            ++b_count;
        } else {
            return 0;
        }
        ++text;
    }
    return b_count >= 2;
}

int main(void)
{
    IsaevSubsetAutomaton automaton;
    const char *examples[] = {"bb", "aabbb", "abbbb", "a", "aba", "", "bbbb", "aabbab"};
    int index;
    int code;
    unsigned int length;
    unsigned int mask;
    char word[9];
    assert(isaev_regex_construct(&automaton) == 0);
    assert(automaton.subset_count == 5);
    assert(automaton.minimized_count == 4);
    for (index = 0; index < 8; ++index) {
        assert(isaev_regex_accept(&automaton, examples[index]) ==
               isaev_expected_word(examples[index]));
    }
    for (length = 0U; length <= 8U; ++length) {
        unsigned int limit = 1U << length;
        for (mask = 0U; mask < limit; ++mask) {
            unsigned int digit;
            for (digit = 0U; digit < length; ++digit) {
                word[digit] = ((mask & (1U << digit)) != 0U) ? 'b' : 'a';
            }
            word[length] = '\0';
            code = isaev_regex_accept(&automaton, word);
            assert(code == isaev_expected_word(word));
        }
    }
    (void)puts("PASS: Thompson 12 / DFA 5 / minimal DFA 4; 511 words verified");
    return 0;
}
