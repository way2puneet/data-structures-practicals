#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    struct node *next;
};

struct node *top = NULL;

void push(int item) {
    struct node *newNode;
    newNode = (struct node *) malloc(sizeof(struct node));
    if (newNode == NULL) {
        printf("Stack Overflow: memory not available\n");
        return;
    }
    newNode->data = item;
    newNode->next = top;
    top = newNode;
    printf("Pushed %d\n", item);
}

int pop() {
    struct node *temp;
    int item;
    if (top == NULL) {
        printf("Stack Underflow\n");
        return -1;
    }
    temp = top;
    item = temp->data;
    top = top->next;
    free(temp);
    printf("Popped %d\n", item);
    return item;
}

int peek() {
    if (top == NULL) {
        return -1;
    }
    return top->data;
}

void display() {
    struct node *ptr = top;
    if (top == NULL) {
        printf("Stack is empty\n");
        return;
    }
    printf("Stack (top to bottom):");
    while (ptr != NULL) {
        printf(" %d", ptr->data);
        ptr = ptr->next;
    }
    printf("\n");
}

int main() {
    push(10);
    push(20);
    push(30);
    push(40);
    display();
    printf("Top element = %d\n", peek());
    pop();
    pop();
    display();
    pop();
    pop();
    pop();
    display();
    return 0;
}
