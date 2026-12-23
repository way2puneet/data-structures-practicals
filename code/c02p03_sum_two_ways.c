#include <stdio.h>

int main() {
    long size[3] = {10, 100, 1000};
    long n, i, sumLoop, sumFormula, additions;
    int k;

    for (k = 0; k < 3; k++) {
        n = size[k];

        /* method 1: add the numbers one by one */
        sumLoop = 0;
        additions = 0;
        for (i = 1; i <= n; i++) {
            sumLoop = sumLoop + i;
            additions = additions + 1;
        }

        /* method 2: use the formula */
        sumFormula = n * (n + 1) / 2;

        printf("n = %ld\n", n);
        printf("  Sum by loop    = %ld (additions = %ld)\n",
               sumLoop, additions);
        printf("  Sum by formula = %ld\n", sumFormula);
    }
    return 0;
}
