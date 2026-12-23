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

void deleteAtBeginning() {
    struct node *temp = head;
    if (head == NULL) {
        printf("List is empty: underflow\n");
        return;
    }
    head = head->next;
    printf("Deleted from the beginning: %d\n", temp->data);
    free(temp);
}

void deleteAtEnd() {
    struct node *ptr = head, *preptr = NULL;
    if (head == NULL) {
        printf("List is empty: underflow\n");
        return;
    }
    while (ptr->next != NULL) {
        preptr = ptr;
        ptr = ptr->next;
    }
    if (preptr == NULL) {
        head = NULL;
    } else {
        preptr->next = NULL;
    }
    printf("Deleted from the end: %d\n", ptr->data);
    free(ptr);
}

void deleteNode(int key) {
    struct node *ptr = head, *preptr = NULL;
    while (ptr != NULL && ptr->data != key) {
        preptr = ptr;
        ptr = ptr->next;
    }
    if (ptr == NULL) {
        printf("Node %d not found\n", key);
        return;
    }
    if (preptr == NULL) {
        head = ptr->next;
    } else {
        preptr->next = ptr->next;
    }
    printf("Deleted node: %d\n", ptr->data);
    free(ptr);
}

void display() {
    struct node *ptr = head;
    printf("List: ");
    while (ptr != NULL) {
        printf("%d -> ", ptr->data);
        ptr = ptr->next;
    }
    printf("NULL\n");
}

int main() {
    int values[5] = {10, 20, 30, 40, 50};
    createList(values, 5);
    display();
    deleteAtBeginning();
    display();
    deleteAtEnd();
    display();
    deleteNode(30);
    display();
    deleteNode(60);
    deleteAtBeginning();
    deleteAtEnd();
    display();
    deleteAtBeginning();
    return 0;
}
