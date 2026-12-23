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

int countNodes() {
    struct node *ptr = head;
    int count = 0;
    if (head == NULL) {
        return 0;
    }
    do {
        count++;
        ptr = ptr->next;
    } while (ptr != head);
    return count;
}

int main() {
    int values[4] = {10, 20, 30, 40};
    struct node *ptr;
    int i;
    createList(values, 4);
    display();
    printf("Number of nodes = %d\n", countNodes());
    printf("Two rounds:");
    ptr = head;
    for (i = 0; i < 8; i++) {
        printf(" %d", ptr->data);
        ptr = ptr->next;
    }
    printf("\n");
    return 0;
}
