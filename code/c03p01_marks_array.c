#include <stdio.h>

int main() {
    int marks[5] = {62, 85, 47, 91, 73};
    int i, total = 0;

    printf("First element  = %d\n", marks[0]);
    printf("Fourth element = %d\n", marks[3]);

    for (i = 0; i < 5; i++) {
        printf("marks[%d] = %d\n", i, marks[i]);
        total = total + marks[i];
    }
    printf("Total marks = %d\n", total);
    printf("Average marks = %.2f\n", total / 5.0);
    return 0;
}
