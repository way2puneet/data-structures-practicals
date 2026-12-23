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

struct node *findMin(struct node *root) {
    struct node *ptr = root;
    while (ptr->left != NULL) {
        ptr = ptr->left;
    }
    return ptr;
}

struct node *deleteNode(struct node *root, int key) {
    struct node *temp;
    if (root == NULL) {
        printf("Key %d is not found\n", key);
        return NULL;
    }
    if (key < root->data) {
        root->left = deleteNode(root->left, key);
    } else if (key > root->data) {
        root->right = deleteNode(root->right, key);
    } else if (root->left == NULL) {
        temp = root->right;
        free(root);
        return temp;
    } else if (root->right == NULL) {
        temp = root->left;
        free(root);
        return temp;
    } else {
        temp = findMin(root->right);
        root->data = temp->data;
        root->right = deleteNode(root->right, temp->data);
    }
    return root;
}

void show(struct node *root) {
    inorder(root);
    printf("\n");
}

int main() {
    int keys[] = {50, 30, 70, 20, 40, 60, 80, 65};
    int i;
    struct node *root = NULL;
    for (i = 0; i < 8; i++) {
        root = insert(root, keys[i]);
    }
    printf("Inorder sequence :");
    show(root);
    root = deleteNode(root, 20);
    printf("After deleting 20:");
    show(root);
    root = deleteNode(root, 60);
    printf("After deleting 60:");
    show(root);
    root = deleteNode(root, 50);
    printf("After deleting 50:");
    show(root);
    printf("Key at the root  : %d\n", root->data);
    root = deleteNode(root, 45);
    return 0;
}
