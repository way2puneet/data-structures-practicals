#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    struct node *left;
    struct node *right;
};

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

struct node *insert(struct node *root, int key) {
    if (root == NULL) {
        return createNode(key);
    }
    if (key < root->data) {
        root->left = insert(root->left, key);
    } else if (key > root->data) {
        root->right = insert(root->right, key);
    } else {
        printf("Key %d is already present\n", key);
    }
    return root;
}

void inorder(struct node *root) {
    if (root != NULL) {
        inorder(root->left);
        printf(" %d", root->data);
        inorder(root->right);
    }
}

int main() {
    int keys[] = {50, 30, 70, 20, 40, 60, 80, 65};
    int n = 8;
    int i;
    struct node *root = NULL;
    printf("Keys inserted:");
    for (i = 0; i < n; i++) {
        root = insert(root, keys[i]);
        printf(" %d", keys[i]);
    }
    printf("\n");
    root = insert(root, 40);
    printf("Key at the root: %d\n", root->data);
    printf("Left child of the root: %d\n", root->left->data);
    printf("Right child of the root: %d\n", root->right->data);
    printf("Keys in ascending order:");
    inorder(root);
    printf("\n");
    return 0;
}
