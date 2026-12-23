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

void insertAtBeginning(int value) {
    struct node *newNode = createNode(value);
    newNode->next = head;
    head = newNode;
}

void insertAtEnd(int value) {
    struct node *newNode = createNode(value);
    struct node *ptr = head;
    if (head == NULL) {
        head = newNode;
        return;
    }
    while (ptr->next != NULL) {
        ptr = ptr->next;
    }
    ptr->next = newNode;
}

void insertAfter(int key, int value) {
    struct node *newNode, *ptr = head;
    while (ptr != NULL && ptr->data != key) {
        ptr = ptr->next;
    }
    if (ptr == NULL) {
        printf("Node %d not found\n", key);
        return;
    }
    newNode = createNode(value);
    newNode->next = ptr->next;
    ptr->next = newNode;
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
    insertAtEnd(20);
    insertAtEnd(30);
    insertAtEnd(40);
    display();
    insertAtBeginning(10);
    printf("After inserting 10 at the beginning:\n");
    display();
    insertAtEnd(50);
    printf("After inserting 50 at the end:\n");
    display();
    insertAfter(20, 25);
    printf("After inserting 25 after the node 20:\n");
    display();
    insertAfter(60, 65);
    return 0;
}
