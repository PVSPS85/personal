
#include <stdio.h>
#include <stdlib.h>

// Structure for a tree node
struct Node {
    int data;
    struct Node *left;
    struct Node *right;
};

int main() {
    struct Node *root;

    // Create root node
    root = (struct Node*)malloc(sizeof(struct Node));

    root->data = 10;
    root->left = NULL;
    root->right = NULL;

    // Create left child
    root->left = (struct Node*)malloc(sizeof(struct Node));
    root->left->data = 20;
    root->left->left = NULL;
    root->left->right = NULL;

    // Create right child
    root->right = (struct Node*)malloc(sizeof(struct Node));
    root->right->data = 30;
    root->right->left = NULL;
    root->right->right = NULL;

    // Display tree nodes
    printf("Root Node: %d\n", root->data);
    printf("Left Child: %d\n", root->left->data);
    printf("Right Child: %d\n", root->right->data);

    free(root->left);
    free(root->right);
    free(root);

    return 0;
}
