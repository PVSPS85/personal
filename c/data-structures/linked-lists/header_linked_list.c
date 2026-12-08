
#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    struct node *next;
};

int main() {
    struct node *header, *temp, *newnode;
    int n, i;

    // Creating header node
    header = malloc(sizeof(struct node));

    if (header == NULL)
        return 1;

    header->next = NULL;

    printf("Enter number of nodes: ");
    scanf("%d", &n);

    // Creating data nodes
    temp = header;

    for (i = 0; i < n; i++) {
        newnode = malloc(sizeof(struct node));

        if (newnode == NULL)
            return 1;

        printf("Enter data: ");
        scanf("%d", &newnode->data);

        newnode->next = NULL;

        temp->next = newnode;
        temp = newnode;
    }

    // Traversal (skip header node)
    printf("\nHeader Linked List: ");

    temp = header->next;

    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }

    printf("NULL\n");

    // Free data nodes and header node
    temp = header;

    while (temp != NULL) {
        struct node *del = temp;
        temp = temp->next;
        free(del);
    }

    return 0;
}

/*
DON'T FORGET:

1. Header is a special node.
2. Header does not store ordinary data here.
3. header->next points to first data node.
4. header->next = NULL means empty list.
5. Start traversal from header->next.
6. Do not print the header as data.
7. Free the header node also.
*/
