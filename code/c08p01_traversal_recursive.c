#include <stdio.h>
#include <stdlib.h>

struct node 
{
    int data;
    struct node *left;
    struct node *right;
};

struct node *createNode(int key) 
{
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

void preorder(struct node *root) 
{
    if (root != NULL) {
        printf(" %d", root->data);
        preorder(root->left);
        preorder(root->right);
    }
}

void inorder(struct node *root) 
{
    if (root != NULL) {
        inorder(root->left);
        printf(" %d", root->data);
        inorder(root->right);
    }
}

void postorder(struct node *root) 
{
    if (root != NULL) {
        postorder(root->left);
        postorder(root->right);
        printf(" %d", root->data);
    }
}

int main() 
{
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
