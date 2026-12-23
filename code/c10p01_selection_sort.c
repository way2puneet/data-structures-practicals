#include <stdio.h>
#define SIZE 7

void display(int a[], int n) {
    int i;
    for (i = 0; i < n; i++) {
        printf(" %d", a[i]);
    }
    printf("\n");
}

void selectionSort(int a[], int n) {
    int i, j, min, temp;
    for (i = 0; i < n - 1; i++) {
        min = i;
        for (j = i + 1; j < n; j++) {
            if (a[j] < a[min]) {
                min = j;
            }
        }
        if (min != i) {
            temp = a[i];
            a[i] = a[min];
            a[min] = temp;
        }
        printf("Pass %d:", i + 1);
        display(a, n);
    }
}

int main() {
    int a[SIZE] = {35, 12, 48, 7, 26, 19, 41};
    printf("Unsorted array:");
    display(a, SIZE);
    selectionSort(a, SIZE);
    printf("Sorted array:");
    display(a, SIZE);
    return 0;
}
