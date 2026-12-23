#include <stdio.h>
#define SIZE 7

void display(int a[], int n) {
    int i;
    for (i = 0; i < n; i++) {
        printf(" %d", a[i]);
    }
    printf("\n");
}

int partition(int a[], int low, int high) {
    int pivot = a[high];
    int i = low - 1;
    int j, temp;
    for (j = low; j < high; j++) {
        if (a[j] < pivot) {
            i = i + 1;
            temp = a[i];
            a[i] = a[j];
            a[j] = temp;
        }
    }
    temp = a[i + 1];
    a[i + 1] = a[high];
    a[high] = temp;
    return i + 1;
}

void quickSort(int a[], int low, int high) {
    int p;
    if (low < high) {
        p = partition(a, low, high);
        printf("Pivot %d placed at index %d:", a[p], p);
        display(a, SIZE);
        quickSort(a, low, p - 1);
        quickSort(a, p + 1, high);
    }
}

int main() {
    int a[SIZE] = {35, 12, 48, 7, 26, 19, 41};
    printf("Unsorted array:");
    display(a, SIZE);
    quickSort(a, 0, SIZE - 1);
    printf("Sorted array:");
    display(a, SIZE);
    return 0;
}
