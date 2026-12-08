
#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    struct node *next;
};

int main() {
    struct node *head = NULL, *tail = NULL;
    struct node *newnode, *temp;
    int n, i;

    printf("Enter number of nodes: ");
    scanf("%d", &n);

    // Creating circular linked list
    for (i = 0; i < n; i++) {
        newnode = malloc(sizeof(struct node));

        if (newnode == NULL)
            return 1;

        printf("Enter data: ");
        scanf("%d", &newnode->data);

        if (head == NULL) {
            head = tail = newnode;
            newnode->next = head;
        }
        else {
            tail->next = newnode;
            tail = newnode;
            tail->next = head;
        }
    }

    // Traversing circular linked list
    printf("\nCircular Linked List: ");

    if (head != NULL) {
        temp = head;

        do {
            printf("%d -> ", temp->data);
            temp = temp->next;
        } while (temp != head);

        printf("HEAD\n");
    }

    // Break the circle before freeing memory
    if (tail != NULL)
        tail->next = NULL;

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

1. Last node points to head.
2. There is no NULL at the end.
3. tail->next = head creates the circle.
4. Use do-while for traversal.
5. Stop when temp == head.
6. Normal while(temp != NULL) is not
   suitable for circular traversal.
7. Break the circle before freeing nodes.
*/
