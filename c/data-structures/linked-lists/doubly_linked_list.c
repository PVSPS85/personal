
#include <stdio.h>
#include <stdlib.h>

struct node {
    struct node *prev;
    int data;
    struct node *next;
};

int main() {
    struct node *head = NULL, *temp, *newnode;
    int n, i;

    printf("Enter number of nodes: ");
    scanf("%d", &n);

    // Creating doubly linked list
    for (i = 0; i < n; i++) {
        newnode = malloc(sizeof(struct node));

        if (newnode == NULL)
            return 1;

        printf("Enter data: ");
        scanf("%d", &newnode->data);

        newnode->prev = NULL;
        newnode->next = NULL;

        if (head == NULL) {
            head = temp = newnode;
        }
        else {
            temp->next = newnode;
            newnode->prev = temp;
            temp = newnode;
        }
    }

    // Forward traversal
    printf("\nForward: ");
    temp = head;

    while (temp != NULL) {
        printf("%d ", temp->data);
        if (temp->next == NULL)
            break;
        temp = temp->next;
    }

    // Backward traversal
    printf("\nBackward: ");

    while (temp != NULL) {
        printf("%d ", temp->data);
        temp = temp->prev;
    }

    // Free memory
    temp = head;

    while (temp != NULL) {
        struct node *del = temp;
        temp = temp->next;
        free(del);
    }

    return 0;
}

/*
DON'T FORGET:

1. Every node has prev, data and next.
2. First node's prev is NULL.
3. Last node's next is NULL.
4. temp->next moves forward.
5. temp->prev moves backward.
6. temp->next = newnode connects forward.
7. newnode->prev = temp connects backward.
8. Free dynamically allocated memory.
*/
