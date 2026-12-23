#include <stdio.h>

int main() {
    int a[2][3] = {{1, 2, 3}, {4, 5, 6}};
    int b[3][2] = {{7, 8}, {9, 10}, {11, 12}};
    int c[2][2];
    int m = 2, n = 3;    /* order of A is m x n */
    int p = 3, q = 2;    /* order of B is p x q */
    int i, j, k;

    if (n != p) {
        printf("Multiplication is not possible\n");
        return 0;
    }

    for (i = 0; i < m; i++) {
        for (j = 0; j < q; j++) {
            c[i][j] = 0;
            for (k = 0; k < n; k++) {
                c[i][j] = c[i][j] + a[i][k] * b[k][j];
            }
        }
    }

    printf("Order of A = %d x %d\n", m, n);
    printf("Order of B = %d x %d\n", p, q);
    printf("Order of C = %d x %d\n", m, q);
    printf("Matrix C = A x B:\n");
    for (i = 0; i < m; i++) {
        for (j = 0; j < q; j++) {
            printf("%6d", c[i][j]);
        }
        printf("\n");
    }
    return 0;
}
