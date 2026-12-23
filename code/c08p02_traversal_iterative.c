#include <stdio.h>
#include <stdlib.h>
#define MAX 20

struct node {
    int data;
    struct node *left;
    struct node *right;
};

struct node *stack[MAX];
int top = -1;

void push(struct node *ptr) {
    if (top == MAX - 1) {
        printf("Stack Overflow\n");
        exit(1);
    }
    top = top + 1;
    stack[top] = ptr;
}

struct node *pop() {
    struct node *ptr = stack[top];
    top = top - 1;
    return ptr;
}

struct node *createNode(int key) {
    struct node *newNode;
    newNode = (struct node *)malloc(sizeof(struct node));
    if (newNode == NULL) {
        printf("Memory not available\n");
        exit(1);
    }
    newNode->data = key;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

void preorder(struct node *root) {
    struct node *ptr;
    if (root == NULL) {
        return;
    }
    push(root);
    while (top != -1) {
        ptr = pop();
        printf(" %d", ptr->data);
        if (ptr->right != NULL) {
            push(ptr->right);
        }
        if (ptr->left != NULL) {
            push(ptr->left);
        }
    }
}

void inorder(struct node *root) {
    struct node *ptr = root;
    while (ptr != NULL || top != -1) {
        while (ptr != NULL) {
            push(ptr);
            ptr = ptr->left;
        }
        ptr = pop();
        printf(" %d", ptr->data);
        ptr = ptr->right;
    }
}

void postorder(struct node *root) {
    struct node *second[MAX];
    int top2 = -1;
    struct node *ptr;
    if (root == NULL) {
        return;
    }
    push(root);
    while (top != -1) {
        ptr = pop();
        top2 = top2 + 1;
        second[top2] = ptr;
        if (ptr->left != NULL) {
            push(ptr->left);
        }
        if (ptr->right != NULL) {
            push(ptr->right);
        }
    }
    while (top2 != -1) {
        printf(" %d", second[top2]->data);
        top2 = top2 - 1;
    }
}

int main() {
    struct node *root = createNode(50);
    root->left = createNode(30);
    root->right = createNode(70);
    root->left->left = createNode(20);
    root->left->right = createNode(40);
    root->right->left = createNode(60);
    root->right->right = createNode(80);
    root->right->left->right = createNode(65);

    printf("Preorder  :");
    preorder(root);
    printf("\nInorder   :");
    inorder(root);
    printf("\nPostorder :");
    postorder(root);
    printf("\n");
    return 0;
}
