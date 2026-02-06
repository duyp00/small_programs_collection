#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

bool seen(int currentState, int maxuniquestate, int* uniquestate) {
	for (int i = 0; i < maxuniquestate; i++) {
		if (currentState == uniquestate[i]) return 1;
	}
	return 0;
}

bool seen2(char currentsymb, int maxsymbol, char symbols[]) {
	for (int i = 0; i < maxsymbol; i++) {
		if (currentsymb == symbols[i]) return 1;
	}
	return 0;
}

struct TransitionNode {
    char symbol;
    int dest;
    struct TransitionNode* next;
};

struct DFATransitionNode {
    char symbol;
    struct DFAState *destState;
    struct DFATransitionNode *next;
};

struct Graph {
    int V; // Number of vertices (node)
    struct TransitionNode* array;
};

struct Graph* createGraph(int v) {
    struct Graph* graph = (struct Graph*) malloc(sizeof(struct Graph));
    graph->V = v;
    graph->array = (struct TransitionNode*) malloc(v * sizeof(struct TransitionNode));
    for (int i = 0; i < v; i++) {
        graph->array[i].next = NULL;
    }
    return graph;
}

void addTransition(struct Graph* graph, int src, char symb, int des) {
    struct TransitionNode* newNode = (struct TransitionNode*) malloc(sizeof(struct TransitionNode));
    newNode->symbol = symb;
    newNode->dest = des;
    newNode->next = graph->array[src].next;
    graph->array[src].next = newNode;
}

// DFS that only follows epsilon transitions (Depth first)
void lambdaClosure(struct Graph* graph, int v, bool visited[]) {
    struct TransitionNode* pCrawl = (graph->array[v]).next;
    visited[v] = 1;

    while (pCrawl != NULL) {
        if (pCrawl->symbol == '-' && !visited[pCrawl->dest]) {
            lambdaClosure(graph, pCrawl->dest, visited);
        }
        pCrawl = pCrawl->next;
    }
}

void move(struct Graph* graph, int v, char symb, bool storeresult[]) {
     struct TransitionNode* pCrawl = (graph->array[v]).next;
     while (pCrawl != NULL) {
	    if (pCrawl->symbol == symb && !storeresult[pCrawl->dest]) {
	       storeresult[pCrawl->dest] = 1;
	    }
		pCrawl = pCrawl->next;
     }
}

struct DFAState {
    int *nfaStates; // Dynamic array to store NFA states included in this DFA state
    int numNfaStates; // Number of NFA states in this DFA state
    struct DFATransitionNode *transitions; // List of transitions from this DFA state
};


// Define a struct to map sets of NFA states to DFA states
struct StateMapping {
    struct DFAState *dfaState; // Pointer to the DFA state
    struct StateMapping *next; // Next mapping in the list
};

struct DFAState* findDFAState(struct StateMapping *mapping, int* nfaStates, int numNfaStates) {
    struct StateMapping* current = mapping;
    while (current != NULL) {
        if (current->dfaState->numNfaStates == numNfaStates) {
            bool match = true;
            for (int i = 0; i < numNfaStates; i++) {
                if (current->dfaState->nfaStates[i] != nfaStates[i]) {
                    match = false;
                    break;
                }
            }
            if (match) {
                return current->dfaState;
            }
        }
        current = current->next;
    }
    return NULL;
}

struct DFAState* createDFAState(int *nfaStates, int numNfaStates, struct StateMapping** mapping) {
    // First, check if the DFA state already exists
    struct DFAState* existingState = findDFAState(*mapping, nfaStates, numNfaStates);
    if (existingState != NULL) {
        return existingState;
    }

    struct DFAState* newState = (struct DFAState *)malloc(sizeof(struct DFAState));
    newState->nfaStates = (int *)malloc(numNfaStates * sizeof(int));
    for (int i = 0; i < numNfaStates; i++) {
        newState->nfaStates[i] = nfaStates[i];
    }
    newState->numNfaStates = numNfaStates;

    newState->transitions = NULL;

    // Add the new state to the mapping
    struct StateMapping* newMapping = (struct StateMapping *)malloc(sizeof(struct StateMapping));
    newMapping->dfaState = newState;
    newMapping->next = *mapping;
    *mapping = newMapping;

    return newState;
}

void addDFATransition(struct DFAState* dfaState, char symbol, struct DFAState* destState) {
    // Allocate memory for the new DFA transition node
    struct DFATransitionNode *newTransition = (struct DFATransitionNode *)malloc(sizeof(struct DFATransitionNode));
    newTransition->symbol = symbol; // Set the transition symbol
    newTransition->destState = destState; // Set the destination DFA state
    newTransition->next = dfaState->transitions; // Link the new transition node into the list
    dfaState->transitions = newTransition; // The new node is now the head of the list
}

void printDFA(struct StateMapping* mapping) {
    struct StateMapping *currentMapping = mapping;
    while (currentMapping != NULL) {
        struct DFAState* currentState = currentMapping->dfaState;
        printf("DFA State: ");
        for (int i = 0; i < currentState->numNfaStates; i++) {
            printf("%d ", currentState->nfaStates[i]);
        }

        printf("\n");

        struct DFATransitionNode* currentTransition = currentState->transitions;
        while (currentTransition != NULL) {
            printf("--%c--> ", currentTransition->symbol);

            // Access the DFAState from the transition
            struct DFAState *destState = currentTransition->destState;
            printf("DFA State: ");
            for (int i = 0; i < destState->numNfaStates; i++) {
                printf("%d ", destState->nfaStates[i]);
            }

            printf("\n");

            currentTransition = currentTransition->next;
        }
        printf("\n");
        currentMapping = currentMapping->next;
    }
}

// Helper function to enqueue a DFA state if it's not already processed
void enqueueState(struct DFAState** queue, int *rear, struct DFAState* state) {
    queue[(*rear)++] = state;
}

// Helper function to check if DFA state is already in the queue
bool isStateEnqueued(struct DFAState** queue, int rear, struct DFAState* state) {
    for (int i = 0; i < rear; i++) {
        if (queue[i] == state) {
            return true;
        }
    }
    return false;
}

int main() {
	int numoftransitions;
	printf("number of transitions: ");
	scanf(" %d", &numoftransitions);
	// max unique vertices (states) = num of edges (transitions) + 1 (assume no unreachable vertices)
	int source[numoftransitions], destination[numoftransitions], uniquevertices[numoftransitions+1], numofuniquevertices = 0;
	char symbol[numoftransitions];
	
	printf("transition format: source state, symbol (- for lambda), destination (space-separated)\n");
	for (int i = 0; i < numoftransitions; i++) {
		printf("transition %d: ", i);
		scanf(" %d %c %d", &source[i], &symbol[i], &destination[i]);
	}
	
	for (int i = 0; i <= numoftransitions; i++) {
		uniquevertices[i] = -1;
	}
	
	for (int i = 0; i < numoftransitions; i++) {
		if (!seen(source[i], numoftransitions+1, uniquevertices)) {
			uniquevertices[numofuniquevertices++] = source[i];
		}
		if (!seen(destination[i], numoftransitions+1, uniquevertices)) {
			uniquevertices[numofuniquevertices++] = destination[i];
		}
	}
	
	
	struct Graph* graph = createGraph(numofuniquevertices);
	for (int i = 0; i < numoftransitions; i++) {
		addTransition(graph, source[i], symbol[i], destination[i]);
	}
	
	struct StateMapping* mapping = NULL;

    bool visited[numofuniquevertices];
    for (int i = 0; i < numofuniquevertices; i++) visited[i] = false;
    lambdaClosure(graph, 0, visited);

    // Collect states from the lambda-closure to form the initial DFA state
    int initialDFAStateSet[numofuniquevertices];
    int numInitialDFAStates = 0;
    for (int i = 0; i < numofuniquevertices; i++) {
        if (visited[i]) {
            initialDFAStateSet[numInitialDFAStates++] = i;
        }
    }

    struct DFAState* startState = createDFAState(initialDFAStateSet, numInitialDFAStates, &mapping);

    // Initialize a queue for unprocessed DFA states
    struct DFAState** queue = (struct DFAState **)malloc(numofuniquevertices * sizeof(struct DFAState *));
    int front = 0, rear = 0;

    // Enqueue the start state
    enqueueState(queue, &rear, startState);

    // Array to store all possible input symbols (excluding lambda)
    char symbols[numoftransitions];
    int numSymbols = 0;
	
	for (int i = 0; i < numoftransitions; i++) {
		symbols[i] = '\0';
	}
	
	for (int i = 0; i < numoftransitions; i++) {
		if (!seen2(symbol[i], numoftransitions, symbols) && symbol[i] != '-') {
			symbols[numSymbols++] = symbol[i];
		}
	}

    // Main loop for subset construction
    while (front < rear) {
        struct DFAState* currentDFAState = queue[front++];

        // Process each input symbol
        for (int i = 0; i < numSymbols; i++) {

            // Initialize an array to store the move result for the current symbol
            bool *moveResult = (bool *)calloc(numofuniquevertices, sizeof(bool));

            // Apply 'move' for the current symbol to all NFA states in the current DFA state
            for (int j = 0; j < currentDFAState->numNfaStates; j++) {
                move(graph, currentDFAState->nfaStates[j], symbols[i], moveResult);
            }

            bool* closureResult = (bool *)calloc(numofuniquevertices, sizeof(bool));
            for (int k = 0; k < numofuniquevertices; k++) {
                if (moveResult[k]) {
                    lambdaClosure(graph, k, closureResult);
                }
            }

            // Get NFA states from the closure result
            int* closureStates = (int *)malloc(numofuniquevertices * sizeof(int));
            int numClosureStates = 0;
            for (int l = 0; l < numofuniquevertices; l++) {
                if (closureResult[l]) {
                    closureStates[numClosureStates++] = l;
                }
            }

            // Create a new DFA state or get the existing one from the set of closure states
            struct DFAState* newDFAState = createDFAState(closureStates, numClosureStates, &mapping);

            // Add the transition to the current DFA state
            addDFATransition(currentDFAState, symbols[i], newDFAState);

            // Enqueue the new DFA state if it wasn't already processed
            if (!isStateEnqueued(queue, rear, newDFAState)) {
                enqueueState(queue, &rear, newDFAState);
            }

            free(moveResult);
            free(closureResult);
            free(closureStates);
        }
    }

    printDFA(mapping);

    free(queue);

    return 0;
}