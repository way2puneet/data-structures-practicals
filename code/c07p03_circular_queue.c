#include <stdio.h>
#define MAX 5

int queue[MAX];
int front = -1;
int rear = -1;

void enqueue(int item) {
    if ((rear + 1) % MAX == front) {
        printf("Queue Overflow: cannot insert %d\n", item);
        return;
    }
    if (front == -1) {
        front = 0;
    }
    rear = (rear + 1) % MAX;
    queue[rear] = item;
    printf("Inserted %d at index %d\n", item, rear);
}

void dequeue() {
    if (front == -1) {
        printf("Queue Underflow\n");
        return;
    }
    printf("Deleted %d from index %d\n", queue[front], front);
    if (front == rear) {
        front = -1;
        rear = -1;
    } else {
        front = (front + 1) % MAX;
    }
}

void display() 
{
    int i;
    if (front == -1) {
        printf("Queue is empty\n");
        return;
    }
    printf("Queue:");
    i = front;
    while (i != rear) {
        printf(" %d", queue[i]);
        i = (i + 1) % MAX;
    }
    printf(" %d", queue[rear]);
    printf("   (front = %d, rear = %d)\n", front, rear);
}

int main() 
{
    enqueue(10);
    enqueue(20);
    enqueue(30);
    enqueue(40);
    enqueue(50);
    display();
    enqueue(60);
    dequeue();
    dequeue();
    display();
    enqueue(60);
    enqueue(70);
    display();
    enqueue(80);
    dequeue();
    dequeue();
    dequeue();
    display();
    return 0;
}
