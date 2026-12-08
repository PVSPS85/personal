
#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    struct node *next;
};

// Insert at beginning
void insertBegin(struct node *h, int x) {
    struct node *n = malloc(sizeof(struct node));

    if (n == NULL) return;

    n->data = x;
    n->next = h->next;
    h->next = n;
}

// Insert at end
void insertEnd(struct node *h, int x) {
    struct node *n = malloc(sizeof(struct node));

    if (n == NULL) return;

    n->data = x;
    n->next = NULL;

    while (h->next != NULL)
        h = h->next;

    h->next = n;
}

// Delete at beginning
void deleteBegin(struct node *h) {
    if (h->next == NULL) {
        printf("List is Empty\n");
        return;
    }

    struct node *del = h->next;
    h->next = del->next;
    free(del);
}

// Display
void display(struct node *h) {
    h = h->next;

    while (h != NULL) {
        printf("%d -> ", h->data);
        h = h->next;
    }

    printf("NULL\n");
}

// Search
void search(struct node *h, int key) {
    int pos = 1;

    h = h->next;

    while (h != NULL) {
        if (h->data == key) {
            printf("Found at position %d\n", pos);
            return;
        }

        h = h->next;
        pos++;
    }

    printf("Not Found\n");
}

int main() {
    struct node *header = malloc(sizeof(struct node));

    if (header == NULL) return 1;

    header->next = NULL;

    insertEnd(header, 10);
    insertEnd(header, 20);
    insertBegin(header, 5);

    printf("Header Linked List: ");
    display(header);

    search(header, 20);

    deleteBegin(header);

    printf("After deletion: ");
    display(header);

    // Free all nodes including header
    while (header != NULL) {
        struct node *temp = header;
        header = header->next;
        free(temp);
    }

    return 0;
}

/*
DON'T FORGET:
1. Header is a special node.
2. header->next points to first data node.
3. Insert at beginning changes header->next.
4. Traversal starts from header->next.
5. Header is not displayed as data.
6. Free header also.
*/
