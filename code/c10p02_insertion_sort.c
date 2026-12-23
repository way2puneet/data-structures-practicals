#include <stdio.h>
#define SIZE 7

void display(int a[], int n) {
    int i;
    for (i = 0; i < n; i++) {
        printf(" %d", a[i]);
    }
    printf("\n");
}

void insertionSort(int a[], int n) {
    int i, j, key;
    for (i = 1; i < n; i++) {
        key = a[i];
        j = i - 1;
        while (j >= 0 && a[j] > key) {
            a[j + 1] = a[j];
            j = j - 1;
        }
        a[j + 1] = key;
        printf("Pass %d (key %d):", i, key);
        display(a, n);
    }
}

int main() {
    int a[SIZE] = {35, 12, 48, 7, 26, 19, 41};
    printf("Unsorted array:");
    display(a, SIZE);
    insertionSort(a, SIZE);
    printf("Sorted array:");
    display(a, SIZE);
    return 0;
}
