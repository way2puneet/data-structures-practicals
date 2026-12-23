#include <stdio.h>
#define MAX 5

int dq[MAX];
int front = -1;
int rear = -1;

int isFull() {
    return (rear + 1) % MAX == front;
}

int isEmpty() {
    return front == -1;
}

void insertRear(int item) {
    if (isFull()) {
        printf("DeQueue Overflow: cannot insert %d\n", item);
        return;
    }
    if (isEmpty()) {
        front = 0;
    }
    rear = (rear + 1) % MAX;
    dq[rear] = item;
    printf("Inserted %d at rear, index %d\n", item, rear);
}

void insertFront(int item) {
    if (isFull()) {
        printf("DeQueue Overflow: cannot insert %d\n", item);
        return;
    }
    if (isEmpty()) {
        front = 0;
        rear = 0;
    } else if (front == 0) {
        front = MAX - 1;
    } else {
        front = front - 1;
    }
    dq[front] = item;
    printf("Inserted %d at front, index %d\n", item, front);
}

void deleteFront() {
    if (isEmpty()) {
        printf("DeQueue Underflow\n");
        return;
    }
    printf("Deleted %d from front, index %d\n", dq[front], front);
    if (front == rear) {
        front = -1;
        rear = -1;
    } else {
        front = (front + 1) % MAX;
    }
}

void deleteRear() {
    if (isEmpty()) {
        printf("DeQueue Underflow\n");
        return;
    }
    printf("Deleted %d from rear, index %d\n", dq[rear], rear);
    if (front == rear) {
        front = -1;
        rear = -1;
    } else if (rear == 0) {
        rear = MAX - 1;
    } else {
        rear = rear - 1;
    }
}

void display() {
    int i;
    if (isEmpty()) {
        printf("DeQueue is empty\n");
        return;
    }
    printf("DeQueue:");
    i = front;
    while (i != rear) {
        printf(" %d", dq[i]);
        i = (i + 1) % MAX;
    }
    printf(" %d", dq[rear]);
    printf("   (front = %d, rear = %d)\n", front, rear);
}

int main() {
    insertRear(10);
    insertRear(20);
    insertRear(30);
    display();
    insertFront(40);
    insertFront(50);
    display();
    insertRear(60);
    deleteRear();
    deleteFront();
    display();
    deleteFront();
    display();
    return 0;
}
