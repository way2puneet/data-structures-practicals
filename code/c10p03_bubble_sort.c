#include <stdio.h>
#define SIZE 7

void display(int a[], int n) {
    int i;
    for (i = 0; i < n; i++) {
        printf(" %d", a[i]);
    }
    printf("\n");
}

void bubbleSort(int a[], int n) {
    int i, j, temp, swapped;
    for (i = 0; i < n - 1; i++) {
        swapped = 0;
        for (j = 0; j < n - 1 - i; j++) {
            if (a[j] > a[j + 1]) {
                temp = a[j];
                a[j] = a[j + 1];
                a[j + 1] = temp;
                swapped = 1;
            }
        }
        printf("Pass %d:", i + 1);
        display(a, n);
        if (swapped == 0) {
            printf("No swap in pass %d, so the sorting stops.\n",
                   i + 1);
            break;
        }
    }
}

int main() {
    int a[SIZE] = {35, 12, 48, 7, 26, 19, 41};
    int b[SIZE] = {7, 12, 19, 26, 41, 35, 48};
    printf("First list:");
    display(a, SIZE);
    bubbleSort(a, SIZE);
    printf("Second list:");
    display(b, SIZE);
    bubbleSort(b, SIZE);
    return 0;
}
