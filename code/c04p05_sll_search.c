#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    struct node *next;
};

struct node *head = NULL;

struct node *createNode(int value) {
    struct node *newNode;
    newNode = (struct node *) malloc(sizeof(struct node));
    if (newNode == NULL) {
        printf("Memory not available\n");
        exit(1);
    }
    newNode->data = value;
    newNode->next = NULL;
    return newNode;
}

void createList(int a[], int n) {
    struct node *newNode, *last = NULL;
    int i;
    for (i = 0; i < n; i++) {
        newNode = createNode(a[i]);
        if (head == NULL) {
            head = newNode;
        } else {
            last->next = newNode;
        }
        last = newNode;
    }
}

/* return the position of key, or 0 if it is absent */
int search(int key) {
    struct node *ptr = head;
    int pos = 1;
    while (ptr != NULL) {
        if (ptr->data == key) {
            return pos;
        }
        ptr = ptr->next;
        pos++;
    }
    return 0;
}

int main() {
    int values[5] = {10, 20, 30, 40, 50};
    int keys[2] = {40, 35};
    int i, pos;
    createList(values, 5);
    for (i = 0; i < 2; i++) {
        pos = search(keys[i]);
        if (pos > 0) {
            printf("%d found at position %d\n", keys[i], pos);
        } else {
            printf("%d not found in the list\n", keys[i]);
        }
    }
    return 0;
}
