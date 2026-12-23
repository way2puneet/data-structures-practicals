#include <stdio.h>
#define MAX 20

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

int factorial(int n) {
    int item;
    int result;
    while (n > 0) {                /* growing phase */
        push(n);
        printf("Pushed %d\n", n);
        n = n - 1;
    }
    result = 1;                    /* value of the base case */
    printf("Base case reached, result = %d\n", result);
    while (top != -1) {            /* returning phase */
        item = pop();
        result = item * result;
        printf("Popped %d, result = %d\n", item, result);
    }
    return result;
}

int main() {
    int n = 4;
    int f;
    f = factorial(n);
    printf("Factorial of %d = %d\n", n, f);
    return 0;
}
