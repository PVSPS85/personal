
#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    struct node *prev, *next;
};

int main() {
    struct node *head = NULL, *tail = NULL;
    struct node *n, *temp;
    int count, key, i, pos = 1;

    printf("Enter number of nodes: ");
    scanf("%d", &count);

    // Create doubly linked list
    for (i = 0; i < count; i++) {
        n = malloc(sizeof(struct node));

        if (n == NULL) return 1;

        printf("Enter data: ");
        scanf("%d", &n->data);

        n->prev = tail;
        n->next = NULL;

        if (head == NULL)
            head = n;
        else
            tail->next = n;

        tail = n;
    }

    printf("Enter element to search: ");
    scanf("%d", &key);

    // Search from beginning
    temp = head;

    while (temp != NULL) {
        if (temp->data == key) {
            printf("Element found at position %d\n", pos);
            break;
        }

        temp = temp->next;
        pos++;
    }

    if (temp == NULL)
        printf("Element Not Found\n");

    // Free memory
    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }

    return 0;
}

/*
DON'T FORGET:
1. Doubly linked list has prev and next.
2. Start searching from head.
3. Compare temp->data with key.
4. Move forward using temp->next.
5. Position starts from 1.
6. NULL means element is not found.
7. Free allocated memory.
*/
