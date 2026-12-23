#include <stdio.h>
#define SIZE 7

void display(int a[], int n) {
    int i;
    for (i = 0; i < n; i++) {
        printf(" %d", a[i]);
    }
    printf("\n");
}

void heapify(int a[], int n, int i) {
    int child = 2 * i + 1;
    int temp;
    while (child < n) {
        if (child + 1 < n && a[child + 1] > a[child]) {
            child = child + 1;    /* the larger child */
        }
        if (a[i] >= a[child]) {
            break;
        }
        temp = a[i];
        a[i] = a[child];
        a[child] = temp;
        i = child;
        child = 2 * i + 1;
    }
}

void heapSort(int a[], int n) {
    int i, temp;
    for (i = n / 2 - 1; i >= 0; i--) {
        heapify(a, n, i);
    }
    printf("Max heap:");
    display(a, n);
    for (i = n - 1; i >= 1; i--) {
        temp = a[0];
        a[0] = a[i];
        a[i] = temp;
        heapify(a, i, 0);
        printf("Pass %d:", n - i);
        display(a, n);
    }
}

int main() {
    int a[SIZE] = {35, 12, 48, 7, 26, 19, 41};
    printf("Unsorted array:");
    display(a, SIZE);
    heapSort(a, SIZE);
    printf("Sorted array:");
    display(a, SIZE);
    return 0;
}
