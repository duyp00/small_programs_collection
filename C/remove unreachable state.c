#include <stdio.h>
#include <stdbool.h>

#define MAX_STATES 100
#define MAX_SYMBOLS 10

typedef struct {
    int transitions[MAX_STATES][MAX_SYMBOLS];
    int numStates;
    int numSymbols;
    int startState;
    bool acceptStates[MAX_STATES];
} DFA;

bool reachable[MAX_STATES] = {false};
int newStateMapping[MAX_STATES];

void dfs(DFA *dfa, int currentState) {
    if (reachable[currentState]) return;
    reachable[currentState] = true;

    for (int symbol = 0; symbol < dfa->numSymbols; symbol++) {
        int nextState = dfa->transitions[currentState][symbol];
        dfs(dfa, nextState);
    }
}

void updateTransitions(DFA *dfa) {
    int newTransitions[MAX_STATES][MAX_SYMBOLS];

    for (int i = 0; i < dfa->numStates; i++) {
        for (int j = 0; j < dfa->numSymbols; j++) {
            if (reachable[i]) {
                int oldState = dfa->transitions[i][j];
                newTransitions[newStateMapping[i]][j] = newStateMapping[oldState];
            }
        }
    }

    for (int i = 0; i < dfa->numStates; i++) {
        for (int j = 0; j < dfa->numSymbols; j++) {
            if (reachable[i]) {
                dfa->transitions[i][j] = newTransitions[i][j];
            }
        }
    }
}

void renumberStates(DFA* dfa) {
    int consecutiveNum = 0;

    for (int i = 0; i < dfa->numStates; i++) {
        if (reachable[i]) {
            newStateMapping[i] = consecutiveNum++;
        }
    }

    dfa->numStates = consecutiveNum; // Update the number of states
    updateTransitions(dfa); // Update the transitions table with new state numbers
}

void removeUnreachableStates(DFA* dfa) {
    dfs(dfa, dfa->startState);

    for (int i = 0; i < dfa->numStates; i++) {
        if (!reachable[i]) {
            printf("State %d is unreachable and removed.\n", i);
        }
    }

    renumberStates(dfa); // Renumber states to have consecutive integers
}

int main() {
    DFA dfa = {
        {{1, 2}, {2, 3}, {2, 3}, {5, 4}, {5, 3}, {5, 5}, {1, 7}, {6, 4}},
        8,
        2,
        0,
        {0, 0, 0, 0, 0, 1, 0, 0}
    };

    removeUnreachableStates(&dfa);

    return 0;
}
