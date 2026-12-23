#include <stdio.h>
#include <string.h>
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

/* reverse the string and interchange ( and ) */
void reverse(char s[]) {
    int i;
    int n = strlen(s);
    char temp;
    for (i = 0; i < n / 2; i++) {
        temp = s[i];
        s[i] = s[n - 1 - i];
        s[n - 1 - i] = temp;
    }
    for (i = 0; i < n; i++) {
        if (s[i] == '(') {
            s[i] = ')';
        } else if (s[i] == ')') {
            s[i] = '(';
        }
    }
}

/* postfix form of the reversed expression */
void toPostfix(char r[], char p[]) {
    int i, j = 0;
    int p1, p2;
    char ch;
    top = -1;
    for (i = 0; r[i] != '\0'; i++) {
        ch = r[i];
        if (isalpha(ch)) {
            p[j++] = ch;
        } else if (ch == '(') {
            push(ch);
        } else if (ch == ')') {
            while (stack[top] != '(') {
                p[j++] = pop();
            }
            pop();                 /* remove the left parenthesis */
        } else {
            while (top != -1) {
                p1 = precedence(stack[top]);
                p2 = precedence(ch);
                if (p1 > p2 || (p1 == p2 && ch == '^')) {
                    p[j++] = pop();
                } else {
                    break;
                }
            }
            push(ch);
        }
    }
    while (top != -1) {
        p[j++] = pop();
    }
    p[j] = '\0';
}

void convert(char infix[]) {
    char r[MAX];
    char p[MAX];
    strcpy(r, infix);
    reverse(r);
    toPostfix(r, p);
    printf("Infix: %s\n", infix);
    printf("    Reversed infix     : %s\n", r);
    printf("    Postfix of reversed: %s\n", p);
    reverse(p);
    printf("    Prefix             : %s\n", p);
}

int main() {
    convert("A+B*C-D");
    convert("(A+B)*(C-D)/E");
    convert("A*B^C^D+E");
    convert("A-B+C");
    return 0;
}
