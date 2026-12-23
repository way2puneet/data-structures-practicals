#include <stdio.h>

#define SIZE 1000

/* number of comparisons made by sequential search */
int sequentialCount(int a[], int n, int key) {
    int i, count = 0;
    for (i = 0; i < n; i++) {
        count++;
        if (a[i] == key) {
            break;
        }
    }
    return count;
}

/* number of comparisons made by binary search */
int binaryCount(int a[], int n, int key) {
    int low = 0, high = n - 1, mid, count = 0;
    while (low <= high) {
        mid = (low + high) / 2;
        count++;
        if (a[mid] == key) {
            break;
        } else if (a[mid] < key) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return count;
}

int main() {
    int a[SIZE];
    int keys[6] = {2, 500, 1000, 1500, 2000, 1001};
    int i;

    /* sorted array of the even numbers 2, 4, 6, ..., 2000 */
    for (i = 0; i < SIZE; i++) {
        a[i] = 2 * (i + 1);
    }

    printf("Number of elements = %d\n", SIZE);
    printf("   Key   Sequential   Binary\n");
    for (i = 0; i < 6; i++) {
        printf("%6d %12d %8d\n", keys[i],
               sequentialCount(a, SIZE, keys[i]),
               binaryCount(a, SIZE, keys[i]));
    }
    return 0;
}
