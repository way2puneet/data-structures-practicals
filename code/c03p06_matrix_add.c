#include <stdio.h>
#define ROWS 2
#define COLS 3

void display(int x[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%5d", x[i][j]);
        }
        printf("\n");
    }
}

int main() {
    int a[ROWS][COLS] = {{2, 4, 6}, {1, 3, 5}};
    int b[ROWS][COLS] = {{7, 1, 3}, {2, 8, 4}};
    int c[ROWS][COLS];
    int i, j;

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            c[i][j] = a[i][j] + b[i][j];
        }
    }

    printf("Matrix A:\n");
    display(a);
    printf("Matrix B:\n");
    display(b);
    printf("Matrix C = A + B:\n");
    display(c);
    return 0;
}
