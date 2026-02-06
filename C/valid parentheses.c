#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#define MAX_SIZE 10000

char stack[MAX_SIZE];

int top = -1;

void push(char x) {
    if (top == MAX_SIZE - 1) {
        printf("Stack overflow\n");
        return;
    }
    top++;
    stack[top] = x;
}

char pop() {
    if (top == -1) return '\0';

    char x = stack[top];
    top--;
    return x;
}

bool is_valid(char* s) {
    int n = strlen(s);
    for (int i = 0; i < n; i++) {
        if (s[i] == '(' || s[i] == '[' || s[i] == '{') push(s[i]);
        else if (s[i] == ')' || s[i] == ']' || s[i] == '}') {
            char x = pop();
            if ((s[i] == ')' && x != '(') || (s[i] == ']' && x != '[') || (s[i] == '}' && x != '{')) return false;
        }
    }
    return top == -1;
}

int main() {
    printf("%d\n", is_valid("([]){}{[()]}([)]"));
}
