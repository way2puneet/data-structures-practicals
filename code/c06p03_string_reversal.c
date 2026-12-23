#include <stdio.h>
#include <string.h>
#define MAX 50

char stack[MAX];
int top = -1;

void push(char ch) {
    if (top == MAX - 1) {
        printf("Stack Overflow\n");
        return;
    }
    top = top + 1;
    stack[top] = ch;
}

char pop() {
    char ch = stack[top];
    top = top - 1;
    return ch;
}

void reverse(char str[]) {
    int i, n = strlen(str);
    for (i = 0; i < n; i++) {
        push(str[i]);
    }
    for (i = 0; i < n; i++) {
        str[i] = pop();
    }
}

int main() {
    char word[] = "PUNJAB";
    char number[] = "12321";

    printf("Original string: %s\n", word);
    reverse(word);
    printf("Reversed string: %s\n", word);

    printf("Original string: %s\n", number);
    reverse(number);
    printf("Reversed string: %s\n", number);
    return 0;
}
