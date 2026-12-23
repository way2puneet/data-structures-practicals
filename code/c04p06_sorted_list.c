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

/* place value so that the list stays in ascending order */
void insertSorted(int value) {
    struct node *newNode = createNode(value);
    struct node *ptr = head, *preptr = NULL;
    while (ptr != NULL && ptr->data < value) {
        preptr = ptr;
        ptr = ptr->next;
    }
    newNode->next = ptr;
    if (preptr == NULL) {
        head = newNode;
    } else {
        preptr->next = newNode;
    }
}

/* return the position of key, or 0 if it is absent */
int searchSorted(int key) {
    struct node *ptr = head;
    int pos = 1;
    while (ptr != NULL && ptr->data <= key) {
        printf(" %d", ptr->data);
        if (ptr->data == key) {
            return pos;
        }
        ptr = ptr->next;
        pos++;
    }
    if (ptr != NULL) {
        printf(" %d", ptr->data);
    }
    return 0;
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
    int values[6] = {40, 10, 60, 30, 50, 20};
    int keys[3] = {40, 35, 70};
    int i, pos;
    for (i = 0; i < 6; i++) {
        insertSorted(values[i]);
    }
    display();
    for (i = 0; i < 3; i++) {
        printf("Searching for %d. Nodes examined:", keys[i]);
        pos = searchSorted(keys[i]);
        if (pos > 0) {
            printf("\n%d found at position %d\n", keys[i], pos);
        } else {
            printf("\n%d not found in the list\n", keys[i]);
        }
    }
    return 0;
}
