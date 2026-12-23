#include <stdio.h>
#define MAX 5

int stack[MAX];
int top = -1;

int isEmpty() {
    return top == -1;
}

int isFull() {
    return top == MAX - 1;
}

void push(int item) {
    if (isFull()) {
        printf("Stack Overflow: %d cannot be pushed\n", item);
        return;
    }
    top = top + 1;
    stack[top] = item;
    printf("Pushed %d\n", item);
}

int pop() {
    int item;
    if (isEmpty()) {
        printf("Stack Underflow\n");
        return -1;
    }
    item = stack[top];
    top = top - 1;
    printf("Popped %d\n", item);
    return item;
}

int peek() {
    if (isEmpty()) {
        return -1;
    }
    return stack[top];
}

void display() {
    int i;
    if (isEmpty()) {
        printf("Stack is empty\n");
        return;
    }
    printf("Stack (top to bottom):");
    for (i = top; i >= 0; i--) {
        printf(" %d", stack[i]);
    }
    printf("\n");
}

int main() {
    int i;
    push(10);
    push(20);
    push(30);
    pop();
    printf("Top element = %d\n", peek());
    push(40);
    push(50);
    push(60);
    push(70);
    display();
    for (i = 1; i <= 6; i++) {
        pop();
    }
    display();
    return 0;
}
