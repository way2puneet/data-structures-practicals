#include <stdio.h>
#define SIZE 7

void display(int a[], int n) {
    int i;
    for (i = 0; i < n; i++) {
        printf(" %d", a[i]);
    }
    printf("\n");
}

void merge(int a[], int low, int mid, int high) {
    int temp[SIZE];
    int i = low;
    int j = mid + 1;
    int k = low;
    while (i <= mid && j <= high) {
        if (a[i] <= a[j]) {
            temp[k] = a[i];
            i++;
        } else {
            temp[k] = a[j];
            j++;
        }
        k++;
    }
    while (i <= mid) {
        temp[k] = a[i];
        i++;
        k++;
    }
    while (j <= high) {
        temp[k] = a[j];
        j++;
        k++;
    }
    for (k = low; k <= high; k++) {
        a[k] = temp[k];
    }
}

void mergeSort(int a[], int low, int high) {
    int mid;
    if (low < high) {
        mid = (low + high) / 2;
        mergeSort(a, low, mid);
        mergeSort(a, mid + 1, high);
        merge(a, low, mid, high);
        printf("Merge %d-%d and %d-%d:", low, mid, mid + 1, high);
        display(a, SIZE);
    }
}

int main() {
    int a[SIZE] = {35, 12, 48, 7, 26, 19, 41};
    printf("Unsorted array:");
    display(a, SIZE);
    mergeSort(a, 0, SIZE - 1);
    printf("Sorted array:");
    display(a, SIZE);
    return 0;
}
