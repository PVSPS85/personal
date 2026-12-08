
#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    struct node *next;
};

// Delete at beginning
struct node* deleteBegin(struct node *head) {
    struct node *temp;

    if (head == NULL)
        return NULL;

    temp = head;
    head = head->next;

    free(temp);
    return head;
}

// Delete at end
struct node* deleteEnd(struct node *head) {
    struct node *temp;

    if (head == NULL)
        return NULL;

    if (head->next == NULL) {
        free(head);
        return NULL;
    }

    temp = head;

    while (temp->next->next != NULL)
        temp = temp->next;

    free(temp->next);
    temp->next = NULL;

    return head;
}

// Delete at a given position (1-based)
struct node* deletePosition(struct node *head, int pos) {
    struct node *temp, *del;
    int i;

    if (head == NULL || pos < 1)
        return head;

    if (pos == 1)
        return deleteBegin(head);

    temp = head;

    for (i = 1; i < pos - 1 && temp != NULL; i++)
        temp = temp->next;

    if (temp == NULL || temp->next == NULL)
        return head;

    del = temp->next;
    temp->next = del->next;

    free(del);

    return head;
}

// Display linked list
void display(struct node *head) {
    while (head != NULL) {
        printf("%d -> ", head->data);
        head = head->next;
    }
    printf("NULL\n");
}

int main() {
    struct node *head = NULL, *temp, *newnode;
    int n, i, pos;

    printf("Enter number of nodes: ");
    scanf("%d", &n);

    // Create linked list
    for (i = 0; i < n; i++) {
        newnode = malloc(sizeof(struct node));

        if (newnode == NULL)
            return 1;

        printf("Enter data: ");
        scanf("%d", &newnode->data);

        newnode->next = NULL;

        if (head == NULL)
            head = temp = newnode;
        else {
            temp->next = newnode;
            temp = newnode;
        }
    }

    printf("\nOriginal List: ");
    display(head);

    // Delete beginning
    head = deleteBegin(head);
    printf("After deleting beginning: ");
    display(head);

    // Delete end
    head = deleteEnd(head);
    printf("After deleting end: ");
    display(head);

    // Delete given position
    printf("Enter position to delete: ");
    scanf("%d", &pos);

    head = deletePosition(head, pos);
    printf("After deleting position: ");
    display(head);

    // Free remaining memory
    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }

    return 0;
}

/*
DON'T FORGET:

1. Deletion means removing a node.
2. Always check whether head == NULL.
3. Beginning: Move head to head->next.
4. End: Reach the second-last node.
5. Position: Find the previous node.
6. Use free() to release deleted node memory.
7. Handle a single-node list separately.
8. Positions start from 1 in this program.
*/
