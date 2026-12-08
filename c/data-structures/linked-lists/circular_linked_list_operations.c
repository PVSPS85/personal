
#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    struct node *next;
};

// Insert at beginning
struct node* insertBegin(struct node *head, int x) {
    struct node *newnode = malloc(sizeof(struct node));
    struct node *temp = head;

    if (newnode == NULL)
        return head;

    newnode->data = x;

    if (head == NULL) {
        newnode->next = newnode;
        return newnode;
    }

    while (temp->next != head)
        temp = temp->next;

    newnode->next = head;
    temp->next = newnode;

    return newnode;
}

// Insert at end
struct node* insertEnd(struct node *head, int x) {
    struct node *newnode = malloc(sizeof(struct node));
    struct node *temp = head;

    if (newnode == NULL)
        return head;

    newnode->data = x;

    if (head == NULL) {
        newnode->next = newnode;
        return newnode;
    }

    while (temp->next != head)
        temp = temp->next;

    temp->next = newnode;
    newnode->next = head;

    return head;
}

// Delete at beginning
struct node* deleteBegin(struct node *head) {
    struct node *temp = head, *del;

    if (head == NULL)
        return NULL;

    if (head->next == head) {
        free(head);
        return NULL;
    }

    while (temp->next != head)
        temp = temp->next;

    del = head;
    head = head->next;
    temp->next = head;

    free(del);
    return head;
}

// Delete at end
struct node* deleteEnd(struct node *head) {
    struct node *temp = head, *del;

    if (head == NULL)
        return NULL;

    if (head->next == head) {
        free(head);
        return NULL;
    }

    while (temp->next->next != head)
        temp = temp->next;

    del = temp->next;
    temp->next = head;

    free(del);
    return head;
}

// Display list
void display(struct node *head) {
    struct node *temp = head;

    if (head == NULL) {
        printf("List is Empty\n");
        return;
    }

    do {
        printf("%d -> ", temp->data);
        temp = temp->next;
    } while (temp != head);

    printf("HEAD\n");
}

int main() {
    struct node *head = NULL;

    head = insertEnd(head, 10);
    head = insertEnd(head, 20);
    head = insertEnd(head, 30);

    printf("Original List: ");
    display(head);

    head = insertBegin(head, 5);
    printf("After beginning insertion: ");
    display(head);

    head = insertEnd(head, 40);
    printf("After end insertion: ");
    display(head);

    head = deleteBegin(head);
    printf("After beginning deletion: ");
    display(head);

    head = deleteEnd(head);
    printf("After end deletion: ");
    display(head);

    // Free remaining nodes
    while (head != NULL) {
        if (head->next == head) {
            free(head);
            head = NULL;
        }
        else {
            struct node *temp = head;

            while (temp->next != head)
                temp = temp->next;

            temp->next = head->next;
            free(head);
            head = temp->next;
        }
    }

    return 0;
}

/*
DON'T FORGET:

1. Last node always points to HEAD.
2. Beginning insertion changes HEAD.
3. End insertion connects newnode to HEAD.
4. Beginning deletion updates HEAD.
5. End deletion finds the second-last node.
6. Use do-while for circular traversal.
7. Handle empty and single-node lists.
8. Maintain the circular connection.
9. Free deleted nodes using free().
*/
