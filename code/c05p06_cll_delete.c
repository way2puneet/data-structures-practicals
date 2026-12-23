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
        newNode->next = head;    /* last node points to first */
        last = newNode;
    }
}

void deleteAtBeginning() {
    struct node *temp = head, *ptr = head;
    if (head == NULL) {
        printf("List is empty: underflow\n");
        return;
    }
    if (head->next == head) {    /* only one node */
        head = NULL;
    } else {
        while (ptr->next != head) {
            ptr = ptr->next;
        }
        head = head->next;
        ptr->next = head;
    }
    printf("Deleted from the beginning: %d\n", temp->data);
    free(temp);
}

void deleteAtEnd() {
    struct node *ptr = head, *preptr = NULL;
    if (head == NULL) {
        printf("List is empty: underflow\n");
        return;
    }
    if (head->next == head) {    /* only one node */
        head = NULL;
    } else {
        while (ptr->next != head) {
            preptr = ptr;
            ptr = ptr->next;
        }
        preptr->next = head;
    }
    printf("Deleted from the end: %d\n", ptr->data);
    free(ptr);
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
    int values[4] = {10, 20, 30, 40};
    createList(values, 4);
    display();
    deleteAtBeginning();
    display();
    deleteAtEnd();
    display();
    deleteAtBeginning();
    display();
    deleteAtEnd();
    display();
    deleteAtBeginning();
    return 0;
}
