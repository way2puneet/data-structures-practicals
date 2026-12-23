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

void display() {
    struct node *ptr = head;
    printf("List: ");
    while (ptr != NULL) {
        printf("%d -> ", ptr->data);
        ptr = ptr->next;
    }
    printf("NULL\n");
}

int countNodes() {
    struct node *ptr = head;
    int count = 0;
    while (ptr != NULL) {
        count++;
        ptr = ptr->next;
    }
    return count;
}

int main() {
    int values[4] = {10, 20, 30, 40};
    createList(values, 4);
    display();
    printf("Number of nodes = %d\n", countNodes());
    return 0;
}
