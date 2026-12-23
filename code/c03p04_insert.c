#include <stdio.h>
#define MAX 7

int a[MAX] = {62, 85, 47, 91, 73};
int n = 5;    /* number of elements stored at present */

void display() {
    int i;
    printf("Array:");
    for (i = 0; i < n; i++) {
        printf(" %d", a[i]);
    }
    printf("   (n = %d)\n", n);
}

void insertAtEnd(int item) {
    if (n == MAX) {
        printf("Overflow: %d cannot be inserted\n", item);
        return;
    }
    a[n] = item;
    n = n + 1;
}

void insertAtPosition(int k, int item) 
{
    int j;
    if (n == MAX) {
        printf("Overflow: %d cannot be inserted\n", item);
        return;
    }
    if (k < 0 || k > n) {
        printf("Invalid position: %d\n", k);
        return;
    }
    for (j = n - 1; j >= k; j--) {
        a[j + 1] = a[j];    /* shift one place to the right */
    }
    a[k] = item;
    n = n + 1;
}

int main() 
{
    display();

    insertAtEnd(66);
    printf("After inserting 66 at the end:\n");
    display();

    insertAtPosition(2, 58);
    printf("After inserting 58 at index 2:\n");
    display();

    insertAtEnd(99);
    return 0;
}
