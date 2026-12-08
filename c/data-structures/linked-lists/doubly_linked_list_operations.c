
#include <stdio.h>
#include <stdlib.h>

struct node {
    struct node *prev;
    int data;
    struct node *next;
};

// Insert at beginning
struct node* insertBegin(struct node *head, int x) {
    struct node *newnode = malloc(sizeof(struct node));

    if (newnode == NULL)
        return head;

    newnode->data = x;
    newnode->prev = NULL;
    newnode->next = head;

    if (head != NULL)
        head->prev = newnode;

    return newnode;
}

// Insert at end
struct node* insertEnd(struct node *head, int x) {
    struct node *newnode = malloc(sizeof(struct node));
    struct node *temp = head;

    if (newnode == NULL)
        return head;

    newnode->data = x;
    newnode->next = NULL;

    if (head == NULL) {
        newnode->prev = NULL;
        return newnode;
    }

    while (temp->next != NULL)
        temp = temp->next;

    temp->next = newnode;
    newnode->prev = temp;

    return head;
}

// Delete at beginning
struct node* deleteBegin(struct node *head) {
    struct node *temp;

    if (head == NULL)
        return NULL;

    temp = head;
    head = head->next;

    if (head != NULL)
        head->prev = NULL;

    free(temp);
    return head;
}

// Delete at end
struct node* deleteEnd(struct node *head) {
    struct node *temp = head;

    if (head == NULL)
        return NULL;

    if (head->next == NULL) {
        free(head);
        return NULL;
    }

    while (temp->next != NULL)
        temp = temp->next;

    temp->prev->next = NULL;
    free(temp);

    return head;
}

// Display forward
void display(struct node *head) {
    while (head != NULL) {
        printf("%d <-> ", head->data);
        head = head->next;
    }
    printf("NULL\n");
}

int main() {
    struct node *head = NULL;

    head = insertBegin(head, 20);
    head = insertBegin(head, 10);
    head = insertEnd(head, 30);

    printf("Original List: ");
    display(head);

    head = deleteBegin(head);
    printf("After deleting beginning: ");
    display(head);

    head = deleteEnd(head);
    printf("After deleting end: ");
    display(head);

    // Free remaining nodes
    while (head != NULL) {
        struct node *temp = head;
        head = head->next;
        free(temp);
    }

    return 0;
}

/*
DON'T FORGET:

1. Doubly linked list has prev and next.
2. Beginning insertion updates head->prev.
3. End insertion updates newnode->prev.
4. Beginning deletion updates head->prev = NULL.
5. End deletion updates previous node's next = NULL.
6. Always update both directions correctly.
7. Handle empty and single-node lists.
8. Free deleted nodes using free().
*/
