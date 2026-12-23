#include <stdio.h>
#include <stdlib.h>
#include <math.h>

long factorial(int n) {
    long f = 1;
    int i;
    for (i = 2; i <= n; i++) {
        f = f * i;
    }
    return f;
}

int main() {
    int a[5] = {62, 85, 47, 91, 73};
    int i, sum = 0;

    printf("floor(3.7)  = %.0f\n", floor(3.7));
    printf("ceil(3.2)   = %.0f\n", ceil(3.2));
    printf("floor(-3.7) = %.0f\n", floor(-3.7));
    printf("(int) -3.7  = %d\n", (int) -3.7);
    printf("abs(-15)    = %d\n", abs(-15));
    printf("25 %% 7      = %d\n", 25 % 7);

    for (i = 0; i < 5; i++) {
        sum = sum + a[i];
    }
    printf("Sum of the array = %d\n", sum);
    printf("5!          = %ld\n", factorial(5));
    printf("P(5, 2)     = %ld\n",
           factorial(5) / factorial(5 - 2));
    printf("2 to the power 10 = %.0f\n", pow(2, 10));
    printf("log2 of 1000      = %.2f\n",
           log(1000) / log(2));
    return 0;
}
