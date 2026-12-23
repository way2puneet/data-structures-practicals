#include <stdio.h>
#define ROWS 4
#define COLS 5
#define MAX 10

int triplet[MAX + 1][3];

/* store the non-zero elements of a[][] in triplet[][] */
void toTriplet(int a[ROWS][COLS]) {
    int i, j, k = 0;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (a[i][j] != 0) {
                k++;
                triplet[k][0] = i;
                triplet[k][1] = j;
                triplet[k][2] = a[i][j];
            }
        }
    }
    triplet[0][0] = ROWS;
    triplet[0][1] = COLS;
    triplet[0][2] = k;
}

/* print the full matrix again from its triplets */
void displayMatrix() {
    int i, j, k = 1;
    for (i = 0; i < triplet[0][0]; i++) {
        for (j = 0; j < triplet[0][1]; j++) {
            if (k <= triplet[0][2] && triplet[k][0] == i
                    && triplet[k][1] == j) {
                printf("%3d", triplet[k][2]);
                k++;
            } else {
                printf("%3d", 0);
            }
        }
        printf("\n");
    }
}

int main() {
    int a[ROWS][COLS] = {
        {0, 0, 9, 0, 0},
        {0, 0, 0, 0, 0},
        {4, 0, 0, 0, 0},
        {0, 0, 0, 7, 0}
    };
    int k;

    toTriplet(a);
    printf("Triplet representation:\n");
    printf("Row Column Value\n");
    for (k = 0; k <= triplet[0][2]; k++) {
        printf("%3d %6d %5d\n", triplet[k][0],
               triplet[k][1], triplet[k][2]);
    }
    printf("Matrix obtained from the triplets:\n");
    displayMatrix();
    return 0;
}
