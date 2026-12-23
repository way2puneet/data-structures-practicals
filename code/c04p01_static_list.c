#include <stdio.h>
#define MAX 8

int data[MAX];
int next[MAX];
int head = -1;
int avail = 0;

/* join all the free cells into one list */
void initialize() {
    int i;
    for (i = 0; i < MAX - 1; i++) {
        next[i] = i + 1;
    }
    next[MAX - 1] = -1;
}

/* take one cell from the list of free cells */
int getCell() {
    int cell = avail;
    if (avail == -1) {
        printf("Overflow: no free cell\n");
    } else {
        avail = next[avail];
    }
    return cell;
}

void insertAtBeginning(int item) {
    int cell = getCell();
    if (cell != -1) {
        data[cell] = item;
        next[cell] = head;
        head = cell;
    }
}

void insertAfter(int key, int item) {
    int cell, ptr = head;
    while (ptr != -1 && data[ptr] != key) {
        ptr = next[ptr];
    }
    if (ptr == -1) {
        printf("%d not found\n", key);
        return;
    }
    cell = getCell();
    if (cell != -1) {
        data[cell] = item;
        next[cell] = next[ptr];
        next[ptr] = cell;
    }
}

void deleteItem(int key) {
    int ptr = head, preptr = -1;
    while (ptr != -1 && data[ptr] != key) {
        preptr = ptr;
        ptr = next[ptr];
    }
    if (ptr == -1) {
        printf("%d not found\n", key);
        return;
    }
    if (preptr == -1) {
        head = next[ptr];
    } else {
        next[preptr] = next[ptr];
    }
    next[ptr] = avail;    /* give the cell back */
    avail = ptr;
}

void display() {
    int ptr = head;
    printf("List:");
    while (ptr != -1) {
        printf(" %d", data[ptr]);
        ptr = next[ptr];
    }
    printf("   (head = %d, avail = %d)\n", head, avail);
}

int main() {
    initialize();
    insertAtBeginning(40);
    insertAtBeginning(20);
    insertAtBeginning(10);
    display();
    printf("After inserting 30 after 20:\n");
    insertAfter(20, 30);
    display();
    printf("After deleting 20:\n");
    deleteItem(20);
    display();
    printf("After inserting 5 at the beginning:\n");
    insertAtBeginning(5);
    display();
    return 0;
}
