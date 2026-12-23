#include <stdio.h>

int main() {
    int marks[3][4] = {
        {62, 85, 47, 91},
        {73, 58, 66, 80},
        {55, 79, 88, 64}
    };
    int i, j, total;

    printf("Marks of three students in four subjects:\n");
    for (i = 0; i < 3; i++) {
        total = 0;
        for (j = 0; j < 4; j++) {
            printf("%5d", marks[i][j]);
            total = total + marks[i][j];
        }
        printf("    Total = %d\n", total);
    }
    printf("marks[1][2] = %d\n", marks[1][2]);
    return 0;
}
