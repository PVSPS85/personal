
#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    struct node *next;
};

struct node *top = NULL;

// PUSH operation
void push(int x) {
    struct node *newnode = malloc(sizeof(struct node));

    if (newnode == NULL) {
        printf("Stack Overflow\n");
        return;
    }

    newnode->data = x;
    newnode->next = top;
    top = newnode;

    printf("%d pushed\n", x);
}

// POP operation
void pop() {
    struct node *temp;

    if (top == NULL) {
        printf("Stack Underflow\n");
        return;
    }

    temp = top;
    printf("Deleted: %d\n", top->data);

    top = top->next;
    free(temp);
}

// PEEK operation
void peek() {
    if (top == NULL)
        printf("Stack is Empty\n");
    else
        printf("Top Element: %d\n", top->data);
}

// DISPLAY operation
void display() {
    struct node *temp = top;

    if (top == NULL) {
        printf("Stack is Empty\n");
        return;
    }

    printf("Stack: ");

    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }

    printf("NULL\n");
}

int main() {
    int choice, x;

    do {
        printf("\n1. PUSH");
        printf("\n2. POP");
        printf("\n3. PEEK");
        printf("\n4. DISPLAY");
        printf("\n5. EXIT");

        printf("\nEnter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter element: ");
                scanf("%d", &x);
                push(x);
                break;

            case 2:
                pop();
                break;

            case 3:
                peek();
                break;

            case 4:
                display();
                break;

            case 5:
                printf("Exiting...");
                break;

            default:
                printf("Invalid Choice\n");
        }

    } while (choice != 5);

    // Free remaining nodes
    while (top != NULL) {
        struct node *temp = top;
        top = top->next;
        free(temp);
    }

    return 0;
}

/*
DON'T FORGET:

1. Stack follows LIFO.
2. TOP points to the first node.
3. PUSH inserts at the beginning.
4. POP deletes from the beginning.
5. PEEK displays the top element.
6. TOP == NULL means stack is empty.
7. POP on empty stack causes underflow.
8. Memory allocation failure is overflow.
9. Always free deleted nodes.
*/
