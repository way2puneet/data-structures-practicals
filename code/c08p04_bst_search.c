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

struct node *search(struct node *root, int key) {
    struct node *ptr = root;
    while (ptr != NULL) {
        printf(" %d", ptr->data);
        if (key == ptr->data) {
            return ptr;
        }
        if (key < ptr->data) {
            ptr = ptr->left;
        } else {
            ptr = ptr->right;
        }
    }
    return NULL;
}

void report(struct node *root, int key) {
    struct node *result;
    printf("Searching for %d. Keys compared:", key);
    result = search(root, key);
    if (result != NULL) {
        printf("\nKey %d is found\n", key);
    } else {
        printf("\nKey %d is not found\n", key);
    }
}

struct node *findMin(struct node *root) {
    struct node *ptr = root;
    while (ptr->left != NULL) {
        ptr = ptr->left;
    }
    return ptr;
}

struct node *findMax(struct node *root) {
    struct node *ptr = root;
    while (ptr->right != NULL) {
        ptr = ptr->right;
    }
    return ptr;
}

int main() {
    int keys[] = {50, 30, 70, 20, 40, 60, 80, 65};
    int i;
    struct node *root = NULL;
    for (i = 0; i < 8; i++) {
        root = insert(root, keys[i]);
    }
    report(root, 65);
    report(root, 45);
    report(root, 50);
    printf("Smallest key: %d\n", findMin(root)->data);
    printf("Largest key: %d\n", findMax(root)->data);
    return 0;
}
