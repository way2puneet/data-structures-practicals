#include <stdio.h>
#define MAX 50

char stack[MAX];
int top = -1;

void push(char ch) {
    if (top < MAX - 1) {
        top = top + 1;
        stack[top] = ch;
    }
}

char pop() {
    char ch = stack[top];
    top = top - 1;
    return ch;
}

int isPair(char open, char close) {
    return (open == '(' && close == ')')
        || (open == '{' && close == '}')
        || (open == '[' && close == ']');
}

void check(char exp[]) {
    int i;
    char ch;
    top = -1;
    printf("%-18s: ", exp);
    for (i = 0; exp[i] != '\0'; i++) {
        ch = exp[i];
        if (ch == '(' || ch == '{' || ch == '[') {
            push(ch);
        } else if (ch == ')' || ch == '}' || ch == ']') {
            if (top == -1) {
                printf("Not balanced, extra %c\n", ch);
                return;
            }
            if (!isPair(pop(), ch)) {
                printf("Not balanced, wrong %c\n", ch);
                return;
            }
        }
    }
    if (top == -1) {
        printf("Balanced\n");
    } else {
        printf("Not balanced, %c is not closed\n", pop());
    }
}

int main() {
    check("{A + [B * (C - D)]}");
    check("(A + B] * C");
    check("(A + B)) - C");
    check("((A + B) * C");
    return 0;
}
