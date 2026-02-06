#include <stdlib.h>
#include <stdio.h>

//Implement stack using linked list

struct stack {
    int data;
	struct stack* next;
};
struct stack *top = NULL;

void push(int input) {
    struct stack* new_node = malloc(sizeof(struct stack));
	printf("push %d\n", input);
	new_node->data = input;
	new_node->next = top; // new node points to previous node
	top = new_node; // make a copy of current 'new' node in this function call to let 'new' node in next call point to previous node
}

// return 1 if the stack is empty otherwise 0
int is_empty() {
	if (top == NULL) return 1;
	else return 0;
}

void pop() {
	if (is_empty()) printf("stack is empty\n");
	else {
		struct stack* top2 = top;
		printf("pop %d\n", top->data);
		top = top->next; // top now points to second recent node
		free(top2);
    }
}

void printstack() {
	struct stack* current = top;
	printf("stack is ");
	while (current != NULL) {
		printf("%d ", current->data);
		current = current->next;
	}
	printf("\n");

}
int main() {
	push(1); push(3); push(5); push(7); push(9);
	printstack();
	pop(); pop();
	printstack();
	push(2); push(4); push(6);
	printstack();
	pop(); pop();
	printstack();
}
