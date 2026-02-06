// NOT support unreachable states! i find it practically not worth implementing
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

bool comparearray(int stategroup[], int shadow[], int nStates) {
	for (int i = 0; i < nStates; i++) {
		if (stategroup[i] != shadow[i]) return 0;
	}
	return 1;
}

bool accepted(int currentState, int nAcceptStates, int *acceptStates) {
	for (int i = 0; i < nAcceptStates; i++) {
		if (currentState == acceptStates[i]) return 1;
	}
	return 0;
}

bool distinguish(int state1, int state2, int shadow[], int nSymbols, int transition[][nSymbols]) {
	for (int i = 0; i < nSymbols; i++) {
		if (shadow[transition[state1][i]] != shadow[transition[state2][i]]) return 1;
	}
	return 0;
}

int DFA(int group, int symbolindex, int stategroup[], int nStates, int nSymbols, int transition[][nSymbols]) {
	for (int i = 0; i < nStates; i++) {
		if (stategroup[i] == group) return stategroup[transition[i][symbolindex]];
	}
}

int main() {
	int nStates, nAcceptStates;
	char alphabet[58];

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

	int stategroup[nStates], shadow[nStates];

	for (int i = 0; i < nStates; i++) {
		if (accepted(i, nAcceptStates, acceptStates)) {
			stategroup[i] = 1;
			shadow[i] = 1;
		}
		else {
			stategroup[i] = 0;
			shadow[i] = 0;
		}
	}
	int currentgroup;
	while (1) {

		currentgroup = -1;
		int consideredstate[nStates], numofconsidered = 0;
		// clear the consideredstate array
		for (int i = 0; i < nStates; i++) {
			consideredstate[i] = -1; // contain no state yet
		}

		for (int j = 0; j < nStates; j++) {
			if (accepted(j, numofconsidered, consideredstate)==0) {
				consideredstate[numofconsidered] = j;
				numofconsidered++;
				currentgroup++;
				stategroup[j] = currentgroup;
				for (int k = j+1; k < nStates; k++) {
					if (shadow[k] == shadow[j] && accepted(k, numofconsidered, consideredstate)==0
						&& distinguish(j, k, shadow, nSymbols, transition)==0) {
							consideredstate[numofconsidered] = k;
							numofconsidered++;
							stategroup[k] = currentgroup;
					}
				}
			}
		}

		if (comparearray(stategroup, shadow, nStates)) break;
		else { // update the shadow array so that it become stategroup array
		     for (int i = 0; i < nStates; i++) {
				 shadow[i] = stategroup[i];
			 }
		}

	}
	// print classes (stategroup array)
	for (int i = 0; i < nStates; i++) {
		printf("state %d is in group %d\n", i, stategroup[i]);
	}

	printf("minimized DFA:\nfinal group: ");
	for (int i = 0; i <= currentgroup; i++) {
		for (int j = 0; j < nStates; j++) {
			if (accepted(j, nAcceptStates, acceptStates) == 1 && stategroup[j] == i) {
				printf("%d ", i);
				break;
			}
		}
	}
	printf("\ntable:\n");

    for (int i = 0; i <= currentgroup; i++) {
        for (int j = 0; j < nSymbols; j++) {
            printf("%d ", DFA(i, j, stategroup, nStates, nSymbols, transition));
        }
		printf("\n");
    }

	return 0;
}
