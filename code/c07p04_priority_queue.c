#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    int priority;
    struct node *next;
};

struct node *front = NULL;

void enqueue(int item, int priority) {
    struct node *newNode, *ptr;
    newNode = (struct node *) malloc(sizeof(struct node));
    if (newNode == NULL) {
        printf("Queue Overflow: memory not available\n");
        exit(1);
    }
    newNode->data = item;
    newNode->priority = priority;
    if (front == NULL || priority < front->priority) {
        newNode->next = front;       /* insert at the front */
        front = newNode;
    } else {
        ptr = front;
        while (ptr->next != NULL &&
               ptr->next->priority <= priority) {
            ptr = ptr->next;
        }
        newNode->next = ptr->next;   /* insert after ptr */
        ptr->next = newNode;
    }
    printf("Inserted %d with priority %d\n", item, priority);
}

void dequeue() {
    struct node *temp;
    if (front == NULL) {
        printf("Queue Underflow\n");
        return;
    }
    temp = front;
    printf("Deleted %d with priority %d\n",
           temp->data, temp->priority);
    front = front->next;
    free(temp);
}

void display() {
    struct node *ptr;
    if (front == NULL) {
        printf("Priority queue is empty\n");
        return;
    }
    printf("Priority queue:");
    ptr = front;
    while (ptr != NULL) {
        printf(" %d(%d)", ptr->data, ptr->priority);
        ptr = ptr->next;
    }
    printf("\n");
}

int main() {
    enqueue(101, 3);
    enqueue(102, 1);
    enqueue(103, 2);
    enqueue(104, 1);
    enqueue(105, 2);
    display();
    dequeue();
    dequeue();
    display();
    enqueue(106, 1);
    display();
    return 0;
}
