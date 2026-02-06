// this is a nfa transition finder program page 52. there is another nfa2dfa exercise on elearning
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

bool seen(int currentState, int maxuniquestate, int* uniquestate) {
	for (int i = 0; i < maxuniquestate; i++) {
		if (currentState == uniquestate[i]) return 1;
	}
	return 0;
}

void init(bool arr[], bool value, int length) {
	for (int i = 0; i < length; i++)
		arr[i] = value;
	return;
}

void display(bool arr[], int length) {
	for (int i = 0; i < length; i++)
		if (arr[i] == 1) printf("%d ", i);
	return;
}

struct TransitionNode {
    char symbol; // Input symbol for the transition
    int dest; // Destination state
    struct TransitionNode* next, *head;
};

struct Graph {
    int V; // Number of vertices (node)
    struct TransitionNode* array;
};

struct Graph* createGraph(int v) {
    struct Graph* graph = (struct Graph*) malloc(sizeof(struct Graph));
    graph->V = v;
    graph->array = (struct TransitionNode*) malloc(v * sizeof(struct TransitionNode));
    for (int i = 0; i < v; i++)
        (graph->array[i]).head = NULL;
    return graph;
}

void addTransition(struct Graph* graph, int src, char symb, int des) {
    struct TransitionNode* newNode = (struct TransitionNode*) malloc(sizeof(struct TransitionNode));
	newNode->symbol = symb;
    newNode->dest = des;
    newNode->next = (graph->array[src]).head;
    (graph->array[src]).head = newNode;
}

// DFS that only follows epsilon transitions (Depth first)
void lambdaClosure(struct Graph* graph, int v, bool visited[]) {
    struct TransitionNode* pCrawl = (graph->array[v]).head;
    visited[v] = 1;

    while (pCrawl != NULL) {
        if (pCrawl->symbol == '-' && !visited[pCrawl->dest]) {
            lambdaClosure(graph, pCrawl->dest, visited);
        }
        pCrawl = pCrawl->next;
    }
}

void move(struct Graph* graph, int v, char symb, bool storeresult[]) {
     struct TransitionNode* pCrawl = (graph->array[v]).head;
     while (pCrawl != NULL) {
	    if (pCrawl->symbol == symb && !storeresult[pCrawl->dest]) {
	       storeresult[pCrawl->dest] = 1;
	    }
		pCrawl = pCrawl->next;
     }
}

// Example usage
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
			uniquevertices[numofuniquevertices] = source[i];
			numofuniquevertices++;
		}
		if (!seen(destination[i], numoftransitions+1, uniquevertices)) {
			uniquevertices[numofuniquevertices] = destination[i];
			numofuniquevertices++;
		}
	}
	
	struct Graph* graph = createGraph(numofuniquevertices);
	for (int i = 0; i < numoftransitions; i++) {
		addTransition(graph, source[i], symbol[i], destination[i]);
	}
	
	while (1) {
	printf("enter number of states to find transition: ");
	int nStates;
	scanf(" %d", &nStates);
	
	printf("enter states (space-separated): ");
	for (int i = 0; i < nStates; i++) {
		scanf(" %d", &source[i]);
	}
	
	char symb;
	printf("enter symbol: ");
	scanf(" %c", &symb);
	
	bool visited[numofuniquevertices];
	init(visited, 0, numofuniquevertices);
	for (int i = 0; i < nStates; i++) {
		lambdaClosure(graph, source[i], visited);
	}
	
	printf("first lambda closure: ");
	display(visited, numofuniquevertices);

	bool storeresult[numofuniquevertices];
	init(storeresult, 0, numofuniquevertices);
	for (int i = 0; i < numofuniquevertices; i++) {
		if (visited[i] == 1) {
			move(graph, i, symb, storeresult);
		}
	}
	
	printf("\nmove result: ");
	display(storeresult, numofuniquevertices);
	
	//bool visited2[numofuniquevertices];
	init(visited, 0, numofuniquevertices);
	for (int i = 0; i < numofuniquevertices; i++) {
		if (storeresult[i] == 1) {
			lambdaClosure(graph, i, visited);
		}
	}
	
	printf("\nfinal result: ");
	display(visited, numofuniquevertices);
	printf("\n");
	}
	
    return 0;
}
