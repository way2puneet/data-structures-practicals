#include <stdio.h>

int comparisons;    /* comparisons made by the last search */

/* return the index of key in the sorted array a[0..n-1], or -1 */
int binarySearch(int a[], int n, int key) {
    int low = 0, high = n - 1, mid;
    comparisons = 0;
    while (low <= high) {
        mid = (low + high) / 2;
        comparisons++;
        printf("  low = %d, high = %d, mid = %d, a[mid] = %d\n",
               low, high, mid, a[mid]);
        if (a[mid] == key) {
            return mid;
        } else if (a[mid] < key) {
            low = mid + 1;      /* search the right half */
        } else {
            high = mid - 1;     /* search the left half */
        }
    }
    return -1;
}

void showResult(int a[], int n, int key) {
    int index;
    printf("Searching for %d\n", key);
    index = binarySearch(a, n, key);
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
    showResult(roll, n, 40);
    return 0;
}
