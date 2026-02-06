#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX 100

char stack[MAX];
int top = -1;

// Function to push element onto the stack
void push(char item) {
    if (top >= MAX - 1) {
        printf("\nStack Overflow.");
    } else {
        stack[++top] = item;
    }
}

// Function to pop element from the stack
char pop() {
    if (top < 0) {
        printf("\nStack Underflow.");
        return -1;
    } else {
        return stack[top--];
    }
}

// Function to check the precedence of operators
int precedence(char symbol) {
    switch (symbol) {
        case '+':
        case '-':
            return 1;
        case '*':
        case '/':
            return 2;
        case '^':
            return 3;
        default:
            return 0;
    }
}

// Function to convert infix expression to postfix
void infixToPostfix(char infix[], char postfix[]) {
    int i = 0, j = 0;
    char item, x;

    push('(');               // Add '(' to infix expression
    strcat(infix, ")");      // Add ')' to infix expression

    item = infix[i];

    while (item != '\0') {
        if (item == '(') {
            push(item);
        } else if (isdigit(item) || isalpha(item)) {
            postfix[j++] = item;
        } else if (strchr("+-*/^", item)) {
            x = pop();
            while (strchr("+-*/^", x) && precedence(x) >= precedence(item)) {
                postfix[j++] = x;
                x = pop();
            }
            push(x);
            push(item);
        } else if (item == ')') {
            x = pop();
            while (x != '(') {
                postfix[j++] = x;
                x = pop();
            }
        } else {
            printf("\nInvalid infix Expression.\n");
            getchar();
            exit(1);
        }
        item = infix[++i];
    }
    postfix[j] = '\0';
}

int main() {
    char infix[MAX], postfix[MAX];
    printf("Enter Infix expression : ");
    gets(infix);

    infixToPostfix(infix, postfix);
    printf("Postfix Expression: ");
    puts(postfix);

    return 0;
}