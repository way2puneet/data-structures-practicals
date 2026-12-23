#include <stdio.h>

int comparisons;    /* comparisons made by the last search */

/* search key in the sorted part a[low..high]; return index or -1 */
int binarySearch(int a[], int low, int high, int key) {
    int mid;
    printf("  binarySearch(a, %d, %d, %d)", low, high, key);
    if (low > high) {
        printf(": low > high, returns -1\n");
        return -1;                  /* base case: no element left */
    }
    mid = (low + high) / 2;
    comparisons++;
    printf(": mid = %d, a[mid] = %d\n", mid, a[mid]);
    if (a[mid] == key) {
        return mid;                 /* base case: key found */
    }
    if (a[mid] < key) {
        return binarySearch(a, mid + 1, high, key);
    } else {
        return binarySearch(a, low, mid - 1, key);
    }
}

void showResult(int a[], int n, int key) {
    int index;
    printf("Searching for %d\n", key);
    comparisons = 0;
    index = binarySearch(a, 0, n - 1, key);
    if (index == -1) {
        printf("Key %d is not found", key);
    } else {
        printf("Key %d is found at index %d (position %d)",
               key, index, index + 1);
    }
    printf(", comparisons = %d\n", comparisons);
}

int main() {
    int roll[10] = {11, 18, 25, 32, 40, 47, 53, 61, 72, 86};
    int n = 10;

    showResult(roll, n, 25);
    showResult(roll, n, 50);
    return 0;
}
