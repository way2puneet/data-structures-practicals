#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    struct node *next;
};

struct node *front = NULL;
struct node *rear = NULL;

void enqueue(int item) {
    struct node *newNode;
    newNode = (struct node *) malloc(sizeof(struct node));
    if (newNode == NULL) {
        printf("Queue Overflow: memory not available\n");
        exit(1);
    }
    newNode->data = item;
    newNode->next = NULL;
    if (rear == NULL) {          /* first node of the queue */
        front = newNode;
    } else {
        rear->next = newNode;
    }
    rear = newNode;
    printf("Inserted %d\n", item);
}

void dequeue() {
    struct node *temp;
    if (front == NULL) {
        printf("Queue Underflow\n");
        return;
    }
    temp = front;
    printf("Deleted %d\n", temp->data);
    front = front->next;
    if (front == NULL) {         /* last node was deleted */
        rear = NULL;
    }
    free(temp);
}

void peek() {
    if (front == NULL) {
        printf("Queue is empty\n");
    } else {
        printf("Front element = %d\n", front->data);
    }
}

void display() {
    struct node *ptr;
    if (front == NULL) {
        printf("Queue is empty\n");
        return;
    }
    printf("Queue:");
    ptr = front;
    while (ptr != NULL) {
        printf(" %d", ptr->data);
        ptr = ptr->next;
    }
    printf("\n");
}

int main() {
    enqueue(10);
    enqueue(20);
    enqueue(30);
    display();
    dequeue();
    display();
    peek();
    dequeue();
    dequeue();
    display();
    dequeue();
    enqueue(40);
    display();
    return 0;
}
