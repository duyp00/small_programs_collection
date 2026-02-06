#include <stdio.h>
#include <string.h>
#include <stdbool.h>


// Function to find the index of a character in the alphabet array
int findIndex(char alphabet[], char symbol) {
    for (int i = 0; i < strlen(alphabet); i++) {
        if (alphabet[i] == symbol) return i;
    }
    return -1; // Symbol not found
}

bool trapchecker(int nSymbols, int transition[][nSymbols], int currentState) {
	for (int i = 0; i < nSymbols; i++) {
		if (transition[currentState][i] != currentState) return 0; // Not a trap
	}
	return 1; // Is a trap
}

bool accepted(int currentState, int nAcceptStates, int *acceptStates) {
	for (int i = 0; i < nAcceptStates; i++) {
		if (currentState == acceptStates[i]) return 1;
	}
	return 0;
}

int main() {
	int nStates, nAcceptStates;
	char inputString[200], alphabet[58];

    printf("Enter the number of states: ");
    scanf("%d", &nStates);

	printf("Enter the alphabet symbols (no spaces, max = 58): ");
    scanf("%s", alphabet);

	int nSymbols = strlen(alphabet);
	int acceptStates[nStates], transition[nStates][nSymbols];

    // Input the transition table
    printf("Enter the DFA transitions as matrix (separate by spaces/enter, %d rows for states, %d columns for symbols):\n", nStates, nSymbols);
    for (int i = 0; i < nStates; i++) {
        for (int j = 0; j < nSymbols; j++) {
            scanf("%d", &transition[i][j]);
        }
    }

    printf("Enter the number of accept states: ");
    scanf("%d", &nAcceptStates);

    printf("Enter the accept states (space-separated): ");
    for (int i = 0; i < nAcceptStates; i++) {
        scanf("%d", &acceptStates[i]);
    }

    // Input string to check
    printf("Enter the string to check (max length = 200): ");
    scanf("%s", inputString);

    // DFA simulation
    int currentState = 0; // Assuming state 0 is the start state
    for (int i = 0; i < strlen(inputString); i++) {
        int symbolIndex = findIndex(alphabet, inputString[i]);
        if (symbolIndex == -1) {
            printf("Error: Symbol '%c' not in alphabet.\n", inputString[i]);
            return 1;
        }
        currentState = transition[currentState][symbolIndex];
		// If trapped, check if in accept state
		if (trapchecker(nSymbols, transition, currentState)) {
			if (accepted(currentState, nAcceptStates, acceptStates)) {
				printf("String accepted by the DFA.\n");
				return 0;
			}
			printf("String not accepted by the DFA.\n");
			return 0;
		}
    }

    // Check if current state is an accept state
    if (accepted(currentState, nAcceptStates, acceptStates)) {
        printf("String accepted by the DFA.\n");
        return 0;
    }

    printf("String not accepted by the DFA.\n");
    return 0;
}
