
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

struct Node {
    char data;
    struct Node *left;
    struct Node *right;
};

struct Node* createNode(char value) {
    struct Node *newNode;

    newNode = (struct Node*)malloc(sizeof(struct Node));

    if (newNode == NULL)
        return NULL;

    newNode->data = value;
    newNode->left = NULL;
    newNode->right = NULL;

    return newNode;
}

void freeTree(struct Node *root) {
    if (root == NULL)
        return;

    freeTree(root->left);
    freeTree(root->right);
    free(root);
}

int isOperator(char ch) {
    return ch == '+' || ch == '-' ||
           ch == '*' || ch == '/';
}

struct Node* createExpressionTree(char postfix[]) {
    struct Node *stack[100];
    int top = -1;
    int i;

    for (i = 0; postfix[i] != '\0'; i++) {
        char ch = postfix[i];
        struct Node *newNode;

        if (isspace((unsigned char)ch))
            continue;

        if (isdigit((unsigned char)ch)) {
            if (top == 99)
                return NULL;

            newNode = createNode(ch);

            if (newNode == NULL)
                return NULL;

            stack[++top] = newNode;
        }
        else if (isOperator(ch)) {
            struct Node *right, *left;

            if (top < 1)
                return NULL;

            newNode = createNode(ch);

            if (newNode == NULL)
                return NULL;

            right = stack[top--];
            left = stack[top--];

            newNode->left = left;
            newNode->right = right;

            stack[++top] = newNode;
        }
        else {
            return NULL;
        }
    }

    if (top != 0)
        return NULL;

    return stack[top];
}

void inorder(struct Node *root) {
    if (root == NULL)
        return;

    if (isOperator(root->data))
        printf("(");

    inorder(root->left);

    printf("%c", root->data);

    inorder(root->right);

    if (isOperator(root->data))
        printf(")");
}

int evaluate(struct Node *root, int *valid) {
    int leftValue, rightValue;

    if (root == NULL) {
        *valid = 0;
        return 0;
    }

    if (!isOperator(root->data))
        return root->data - '0';

    leftValue = evaluate(root->left, valid);

    if (!(*valid))
        return 0;

    rightValue = evaluate(root->right, valid);

    if (!(*valid))
        return 0;

    switch (root->data) {
        case '+':
            return leftValue + rightValue;

        case '-':
            return leftValue - rightValue;

        case '*':
            return leftValue * rightValue;

        case '/':
            if (rightValue == 0) {
                *valid = 0;
                return 0;
            }
            return leftValue / rightValue;
    }

    *valid = 0;
    return 0;
}

int main() {
    char postfix[100];
    struct Node *root;
    int result, valid = 1;

    printf("Enter postfix expression: ");
    fgets(postfix, sizeof(postfix), stdin);

    root = createExpressionTree(postfix);

    if (root == NULL) {
        printf("Invalid postfix expression!\n");
        return 0;
    }

    printf("\nInfix Expression: ");
    inorder(root);

    result = evaluate(root, &valid);

    if (valid)
        printf("\nEvaluation Result: %d\n", result);
    else
        printf("\nError: Invalid evaluation or division by zero.\n");

    freeTree(root);

    return 0;
}
