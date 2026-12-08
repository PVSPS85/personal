
#include <stdio.h>
#include <stdlib.h>

struct node {
    struct node *prev;
    int data;
    struct node *next;
};

int main() {
    struct node *head = NULL, *tail = NULL;
    struct node *newnode, *temp;
    int n, i;

    printf("Enter number of nodes: ");
    scanf("%d", &n);

    // Creating circular doubly linked list
    for (i = 0; i < n; i++) {
        newnode = malloc(sizeof(struct node));

        if (newnode == NULL)
            return 1;

        printf("Enter data: ");
        scanf("%d", &newnode->data);

        if (head == NULL) {
            head = tail = newnode;
            newnode->next = head;
            newnode->prev = tail;
        }
        else {
            newnode->prev = tail;
            newnode->next = head;

            tail->next = newnode;
            head->prev = newnode;

            tail = newnode;
        }
    }

    // Forward traversal
    printf("\nForward: ");

    if (head != NULL) {
        temp = head;

        do {
            printf("%d ", temp->data);
            temp = temp->next;
        } while (temp != head);
    }

    // Backward traversal
    printf("\nBackward: ");

    if (tail != NULL) {
        temp = tail;

        do {
            printf("%d ", temp->data);
            temp = temp->prev;
        } while (temp != tail);
    }

    // Break circular links
    if (tail != NULL) {
        tail->next = NULL;
        head->prev = NULL;
    }

    // Free allocated memory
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

1. Every node contains prev, data and next.
2. Last node's next points to head.
3. First node's prev points to tail.
4. temp->next moves forward.
5. temp->prev moves backward.
6. Use do-while for circular traversal.
7. Break the circle before freeing memory.
*/
