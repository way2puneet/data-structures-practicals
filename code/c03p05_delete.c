#include <stdio.h>
#define MAX 7

int a[MAX] = {62, 85, 58, 47, 91, 73, 66};
int n = 7;    /* number of elements stored at present */

void display() {
    int i;
    if (n == 0) {
        printf("Array is empty\n");
        return;
    }
    printf("Array:");
    for (i = 0; i < n; i++) {
        printf(" %d", a[i]);
    }
    printf("   (n = %d)\n", n);
}

void deleteFromEnd() {
    if (n == 0) {
        printf("Underflow: no element to delete\n");
        return;
    }
    printf("Deleted element = %d\n", a[n - 1]);
    n = n - 1;
}

void deleteFromPosition(int k) {
    int j, item;
    if (n == 0) {
        printf("Underflow: no element to delete\n");
        return;
    }
    if (k < 0 || k > n - 1) {
        printf("Invalid position: %d\n", k);
        return;
    }
    item = a[k];
    for (j = k; j < n - 1; j++) {
        a[j] = a[j + 1];    /* shift one place to the left */
    }
    n = n - 1;
    printf("Deleted element = %d\n", item);
}

int main() {
    int i;
    display();

    deleteFromEnd();
    display();

    deleteFromPosition(2);
    display();

    for (i = 0; i < 5; i++) {
        deleteFromEnd();
    }
    display();

    deleteFromEnd();
    return 0;
}
