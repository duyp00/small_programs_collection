#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the node structure
typedef struct Node {
    int number;
    int sortedIndex;
    struct Node* next;
} Node;

// Function to create a new node
Node* createNode(int number) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->number = number;
    newNode->sortedIndex = 0; // Will be updated after insertion
    newNode->next = NULL;
    return newNode;
}

// Function to insert node in a sorted manner and update sorted indices
void insertSortedAndUpdateIndex(Node** head, int number) {
    Node* newNode = createNode(number);
    Node* current;

    // Special case for the head end
    if (*head == NULL || (*head)->number >= newNode->number) {
        newNode->next = *head;
        *head = newNode;
    } else {
        // Locate the node before the point of insertion
        current = *head;
        while (current->next != NULL && current->next->number < newNode->number) {
            current = current->next;
        }
        newNode->next = current->next;
        current->next = newNode;
    }
    
    // Update sorted indices
    current = *head;
    int index = 0;
    while (current != NULL) {
        current->sortedIndex = index++;
        current = current->next;
    }
}

// Function to print the linked list
void printList(Node* node) {
    while (node != NULL) {
        printf("Number: %d, Sorted Index: %d\n", node->number, node->sortedIndex);
        node = node->next;
    }
}

int main() {
    Node* head = NULL;
    char input[5];
    
    printf("Enter numbers (type 'stop' to finish): \n");
    while (1) {
        scanf("%s", input);
        if (strcmp(input, "stop") == 0) {
            break;
        }
        insertSortedAndUpdateIndex(&head, atoi(input));
    }

    printf("Sorted Linked List with Indices:\n");
    printList(head);

    // Free allocated memory
    Node* temp;
    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }

    return 0;
}
