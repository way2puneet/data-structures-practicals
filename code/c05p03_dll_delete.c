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

void deleteAtBeginning() {
    struct node *temp = head;
    if (head == NULL) {
        printf("List is empty: underflow\n");
        return;
    }
    head = head->next;
    if (head != NULL) {
        head->prev = NULL;
    }
    printf("Deleted from the beginning: %d\n", temp->data);
    free(temp);
}

void deleteAtEnd() {
    struct node *ptr = head;
    if (head == NULL) {
        printf("List is empty: underflow\n");
        return;
    }
    while (ptr->next != NULL) {
        ptr = ptr->next;
    }
    if (ptr->prev == NULL) {
        head = NULL;
    } else {
        ptr->prev->next = NULL;
    }
    printf("Deleted from the end: %d\n", ptr->data);
    free(ptr);
}

void deleteNode(int key) {
    struct node *ptr = head;
    while (ptr != NULL && ptr->data != key) {
        ptr = ptr->next;
    }
    if (ptr == NULL) {
        printf("Node %d not found\n", key);
        return;
    }
    if (ptr->prev == NULL) {
        head = ptr->next;
    } else {
        ptr->prev->next = ptr->next;
    }
    if (ptr->next != NULL) {
        ptr->next->prev = ptr->prev;
    }
    printf("Deleted node: %d\n", ptr->data);
    free(ptr);
}

/* print the list forward, then backward from the last node */
void display() {
    struct node *ptr = head, *last = NULL;
    printf("Forward :");
    while (ptr != NULL) {
        printf(" %d", ptr->data);
        last = ptr;
        ptr = ptr->next;
    }
    printf("\nBackward:");
    while (last != NULL) {
        printf(" %d", last->data);
        last = last->prev;
    }
    printf("\n");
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
    deleteAtBeginning();
    return 0;
}
