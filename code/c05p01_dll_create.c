#include <stdio.h>
#include <stdlib.h>

struct node {
    struct node *prev;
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
    newNode->prev = NULL;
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
            newNode->prev = last;
        }
        last = newNode;
    }
}

void displayForward() {
    struct node *ptr = head;
    printf("Forward traversal :");
    while (ptr != NULL) {
        printf(" %d", ptr->data);
        ptr = ptr->next;
    }
    printf("\n");
}

void displayBackward() {
    struct node *ptr = head;
    if (head == NULL) {
        printf("List is empty\n");
        return;
    }
    while (ptr->next != NULL) {    /* move to the last node */
        ptr = ptr->next;
    }
    printf("Backward traversal:");
    while (ptr != NULL) {
        printf(" %d", ptr->data);
        ptr = ptr->prev;
    }
    printf("\n");
}

int main() {
    int values[4] = {10, 20, 30, 40};
    createList(values, 4);
    displayForward();
    displayBackward();
    return 0;
}
