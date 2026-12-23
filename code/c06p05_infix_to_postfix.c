#include <stdio.h>
#include <ctype.h>
#define MAX 50

char stack[MAX];
int top = -1;

void push(char item) {
    top = top + 1;
    stack[top] = item;
}

char pop() {
    char item = stack[top];
    top = top - 1;
    return item;
}

int precedence(char op) {
    if (op == '^') {
        return 3;
    }
    if (op == '*' || op == '/') {
        return 2;
    }
    if (op == '+' || op == '-') {
        return 1;
    }
    return 0;                      /* left parenthesis */
}

void infixToPostfix(char infix[], char postfix[]) {
    int i, j = 0;
    int p1, p2;
    char ch;
    top = -1;
    for (i = 0; infix[i] != '\0'; i++) {
        ch = infix[i];
        if (isalpha(ch)) {
            postfix[j++] = ch;
        } else if (ch == '(') {
            push(ch);
        } else if (ch == ')') {
            while (stack[top] != '(') {
                postfix[j++] = pop();
            }
            pop();                 /* remove the left parenthesis */
        } else {
            while (top != -1) {
                p1 = precedence(stack[top]);
                p2 = precedence(ch);
                if (p1 > p2 || (p1 == p2 && ch != '^')) {
                    postfix[j++] = pop();
                } else {
                    break;
                }
            }
            push(ch);
        }
    }
    while (top != -1) {
        postfix[j++] = pop();
    }
    postfix[j] = '\0';
}

void convert(char infix[]) {
    char postfix[MAX];
    infixToPostfix(infix, postfix);
    printf("Infix: %-16s Postfix: %s\n", infix, postfix);
}

int main() {
    convert("A+B*C-D");
    convert("(A+B)*(C-D)/E");
    convert("A*B^C^D+E");
    convert("A+(B*C-D/E^F)*G");
    convert("A^B^C");
    return 0;
}
