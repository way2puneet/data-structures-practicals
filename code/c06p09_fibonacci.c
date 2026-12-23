#include <stdio.h>

int fib(int n) {
    if (n == 0) {
        return 0;                  /* first base case */
    }
    if (n == 1) {
        return 1;                  /* second base case */
    }
    return fib(n - 1) + fib(n - 2);
}

int main() 
{
    int i;
    printf("Fibonacci series:");
    for (i = 0; i < 10; i++) 
    {
        printf(" %d", fib(i));
    }
    printf("\n");
    printf("fib(4) = %d\n", fib(4));
    return 0;
}
