#include <stdio.h>

/* visit every element once and print it */
void traverse(int a[], int n) {
    int i;
    for (i = 0; i < n; i++) {
        printf(" %d", a[i]);
    }
    printf("\n");
}

int main() {
    int marks[5] = {62, 85, 47, 91, 73};
    int n = 5;
    int i;

    printf("Marks before grace:");
    traverse(marks, n);

    /* second traversal: add 5 grace marks to every element */
    for (i = 0; i < n; i++) {
        marks[i] = marks[i] + 5;
    }

    printf("Marks after grace :");
    traverse(marks, n);
    return 0;
}
