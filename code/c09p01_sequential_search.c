#include <stdio.h>

int comparisons;    /* comparisons made by the last search */

/* return the index of key in a[0..n-1], or -1 if it is absent */
int sequentialSearch(int a[], int n, int key) {
    int i;
    comparisons = 0;
    for (i = 0; i < n; i++) {
        comparisons++;
        if (a[i] == key) {
            return i;
        }
    }
    return -1;
}

void showResult(int a[], int n, int key) {
    int index = sequentialSearch(a, n, key);
    if (index == -1) {
        printf("Key %d is not found", key);
    } else {
        printf("Key %d is found at index %d (position %d)",
               key, index, index + 1);
    }
    printf(", comparisons = %d\n", comparisons);
}

int main() {
    int roll[8] = {45, 12, 78, 34, 89, 23, 67, 56};
    int n = 8;
    int i;

    printf("Array:");
    for (i = 0; i < n; i++) {
        printf(" %d", roll[i]);
    }
    printf("\n");

    showResult(roll, n, 89);
    showResult(roll, n, 50);
    showResult(roll, n, 45);
    showResult(roll, n, 56);
    return 0;
}
