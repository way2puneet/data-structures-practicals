#include <stdio.h>

int main() {
    int marks[5] = {62, 85, 47, 91, 73};
    int n = 5;
    int i, large;

    large = marks[0];
    for (i = 1; i < n; i++) {
        if (marks[i] > large) {
            large = marks[i];
        }
    }

    printf("Marks:");
    for (i = 0; i < n; i++) {
        printf(" %d", marks[i]);
    }
    printf("\n");
    printf("Largest marks = %d\n", large);
    return 0;
}
