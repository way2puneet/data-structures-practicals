#include <stdio.h>
#include <ctype.h>
#define MAX 50

int stack[MAX];
int top = -1;

void push(int item) {
    top = top + 1;
    stack[top] = item;
}

int pop() {
    int item = stack[top];
    top = top - 1;
    return item;
}

int power(int base, int exponent) {
    int i;
    int result = 1;
    for (i = 1; i <= exponent; i++) {
        result = result * base;
    }
    return result;
}

int evaluatePostfix(char postfix[]) {
    int i, a, b;
    int result = 0;
    char ch;
    top = -1;
    for (i = 0; postfix[i] != '\0'; i++) {
        ch = postfix[i];
        if (isdigit(ch)) {
            push(ch - '0');        /* digit character to number */
        } else {
            b = pop();             /* second operand */
            a = pop();             /* first operand */
            if (ch == '+') {
                result = a + b;
            } else if (ch == '-') {
                result = a - b;
            } else if (ch == '*') {
                result = a * b;
            } else if (ch == '/') {
                result = a / b;
            } else if (ch == '^') {
                result = power(a, b);
            }
            push(result);
        }
    }
    return pop();
}

int main() {
    printf("562+*84/-  = %d\n", evaluatePostfix("562+*84/-"));
    printf("23^45*+6-  = %d\n", evaluatePostfix("23^45*+6-"));
    printf("82-        = %d\n", evaluatePostfix("82-"));
    printf("72/        = %d\n", evaluatePostfix("72/"));
    return 0;
}
