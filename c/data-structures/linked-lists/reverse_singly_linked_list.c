
#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    struct node *next;
};

int main() {
    struct node *head = NULL, *temp, *n;
    struct node *prev = NULL, *next = NULL;
    int count, i;

    printf("Enter number of nodes: ");
    scanf("%d", &count);

    // Create linked list
    for (i = 0; i < count; i++) {
        n = malloc(sizeof(struct node));

        if (n == NULL) return 1;

        printf("Enter data: ");
        scanf("%d", &n->data);
        n->next = NULL;

        if (head == NULL)
            head = temp = n;
        else {
            temp->next = n;
            temp = n;
        }
    }

    // Reverse linked list
    temp = head;

    while (temp != NULL) {
        next = temp->next;
        temp->next = prev;
        prev = temp;
        temp = next;
    }

    head = prev;

    // Display reversed list
    printf("Reversed List: ");

    temp = head;

    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }

    printf("NULL\n");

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

1. prev stores the previous node.
2. temp stores the current node.
3. next stores the next node.
4. Save next before changing the link.
5. Reverse using temp->next = prev.
6. Move prev and temp forward.
7. Finally, head = prev.
8. This reverses links without creating new nodes.
*/
