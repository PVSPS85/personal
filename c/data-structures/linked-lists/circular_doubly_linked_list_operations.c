
#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    struct node *prev, *next;
};

// Insert at beginning
struct node* insertBegin(struct node *head, int x) {
    struct node *n = malloc(sizeof(struct node));

    if (n == NULL) return head;

    n->data = x;

    if (head == NULL) {
        n->next = n->prev = n;
        return n;
    }

    struct node *tail = head->prev;

    n->next = head;
    n->prev = tail;
    tail->next = n;
    head->prev = n;

    return n;
}

// Insert at end
struct node* insertEnd(struct node *head, int x) {
    struct node *n = malloc(sizeof(struct node));

    if (n == NULL) return head;

    n->data = x;

    if (head == NULL) {
        n->next = n->prev = n;
        return n;
    }

    struct node *tail = head->prev;

    n->next = head;
    n->prev = tail;
    tail->next = n;
    head->prev = n;

    return head;
}

// Delete at beginning
struct node* deleteBegin(struct node *head) {
    if (head == NULL) return NULL;

    if (head->next == head) {
        free(head);
        return NULL;
    }

    struct node *tail = head->prev;
    struct node *del = head;

    head = head->next;
    head->prev = tail;
    tail->next = head;

    free(del);
    return head;
}

// Delete at end
struct node* deleteEnd(struct node *head) {
    if (head == NULL) return NULL;

    if (head->next == head) {
        free(head);
        return NULL;
    }

    struct node *tail = head->prev;

    tail->prev->next = head;
    head->prev = tail->prev;

    free(tail);
    return head;
}

// Display forward
void display(struct node *head) {
    if (head == NULL) {
        printf("Empty\n");
        return;
    }

    struct node *temp = head;

    do {
        printf("%d ", temp->data);
        temp = temp->next;
    } while (temp != head);

    printf("\n");
}

// Free memory
void freeList(struct node *head) {
    if (head == NULL) return;

    struct node *temp = head->next;

    while (temp != head) {
        struct node *del = temp;
        temp = temp->next;
        free(del);
    }

    free(head);
}

int main() {
    struct node *head = NULL;

    head = insertEnd(head, 10);
    head = insertEnd(head, 20);
    head = insertEnd(head, 30);

    printf("Original: ");
    display(head);

    head = insertBegin(head, 5);
    printf("After beginning insertion: ");
    display(head);

    head = deleteBegin(head);
    printf("After beginning deletion: ");
    display(head);

    head = deleteEnd(head);
    printf("After end deletion: ");
    display(head);

    freeList(head);

    return 0;
}

/*
DON'T FORGET:
1. Every node has prev and next.
2. tail = head->prev.
3. tail->next must point to head.
4. head->prev must point to tail.
5. Update both links during insertion.
6. Handle a single-node list separately.
7. Free all allocated nodes.
*/
