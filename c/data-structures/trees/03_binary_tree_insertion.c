#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *left;
    struct Node *right;
};

struct Node* createNode(int value) {
    struct Node *newNode;

    newNode = (struct Node*)malloc(sizeof(struct Node));

    newNode->data = value;
    newNode->left = NULL;
    newNode->right = NULL;

    return newNode;
}

void insertNode(struct Node *root, int value) {
    struct Node *queue[100];
    struct Node *temp;

    int front = 0, rear = 0;

    queue[rear++] = root;

    while (front < rear) {
        temp = queue[front++];

        if (temp->left == NULL) {
            temp->left = createNode(value);
            return;
        } else {
            queue[rear++] = temp->left;
        }

        if (temp->right == NULL) {
            temp->right = createNode(value);
            return;
        } else {
            queue[rear++] = temp->right;
        }
    }
}

void display(struct Node *root) {
    struct Node *queue[100];
    struct Node *temp;

    int front = 0, rear = 0;

    queue[rear++] = root;

    while (front < rear) {
        temp = queue[front++];

        printf("%d ", temp->data);

        if (temp->left != NULL)
            queue[rear++] = temp->left;

        if (temp->right != NULL)
            queue[rear++] = temp->right;
    }
}

int main() {
    struct Node *root = createNode(10);

    root->left = createNode(20);
    root->right = createNode(30);

    int value;

    printf("Enter value to insert: ");
    scanf("%d", &value);

    insertNode(root, value);

    printf("Tree after insertion:\n");
    display(root);

    return 0;
}
