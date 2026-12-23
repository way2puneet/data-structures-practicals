#include <stdio.h>

int fact(int n) {
    if (n == 0) {
        return 1;                  /* base case */
    }
    return n * fact(n - 1);        /* recursive case */
}

int main() {
    int i;
    for (i = 0; i <= 5; i++) {
        printf("Factorial of %d = %d\n", i, fact(i));
    }
    return 0;
}
