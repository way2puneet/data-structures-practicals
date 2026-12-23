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
    struct node *ptr = head;
    if (head == NULL) {
        head = newNode;
        newNode->next = head;
        return;
    }
    while (ptr->next != head) {
        ptr = ptr->next;
    }
    newNode->next = head;
    ptr->next = newNode;
    head = newNode;          /* the new node becomes the first */
}

void insertAtEnd(int value) {
    struct node *newNode = createNode(value);
    struct node *ptr = head;
    if (head == NULL) {
        head = newNode;
        newNode->next = head;
        return;
    }
    while (ptr->next != head) {
        ptr = ptr->next;
    }
    newNode->next = head;
    ptr->next = newNode;     /* head is not changed */
}

void display() {
    struct node *ptr = head;
    if (head == NULL) {
        printf("List is empty\n");
        return;
    }
    printf("List: ");
    do {
        printf("%d -> ", ptr->data);
        ptr = ptr->next;
    } while (ptr != head);
    printf("(back to %d)\n", head->data);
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
    return 0;
}
