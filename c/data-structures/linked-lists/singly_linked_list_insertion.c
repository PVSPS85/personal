
#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    struct node *next;
};

// Insert at beginning
struct node* insertBegin(struct node *head, int x) {
    struct node *newnode = malloc(sizeof(struct node));

    if (newnode == NULL)
        return head;

    newnode->data = x;
    newnode->next = head;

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

    if (head == NULL)
        return newnode;

    while (temp->next != NULL)
        temp = temp->next;

    temp->next = newnode;

    return head;
}

// Insert at specific position (1-based)
struct node* insertPosition(struct node *head, int x, int pos) {
    struct node *newnode, *temp = head;
    int i;

    if (pos < 1)
        return head;

    if (pos == 1)
        return insertBegin(head, x);

    for (i = 1; i < pos - 1 && temp != NULL; i++)
        temp = temp->next;

    if (temp == NULL)
        return head;

    newnode = malloc(sizeof(struct node));

    if (newnode == NULL)
        return head;

    newnode->data = x;
    newnode->next = temp->next;
    temp->next = newnode;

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
    int n, i, x, pos;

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

    // Beginning insertion
    printf("Enter value for beginning: ");
    scanf("%d", &x);
    head = insertBegin(head, x);

    printf("After beginning insertion: ");
    display(head);

    // End insertion
    printf("Enter value for end: ");
    scanf("%d", &x);
    head = insertEnd(head, x);

    printf("After end insertion: ");
    display(head);

    // Position insertion
    printf("Enter value and position: ");
    scanf("%d%d", &x, &pos);
    head = insertPosition(head, x, pos);

    printf("After position insertion: ");
    display(head);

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
1. Beginning: newnode->next = head.
2. Update head after beginning insertion.
3. End: Traverse until temp->next == NULL.
4. Position: Reach the previous node.
5. Connect newnode->next first.
6. Then update temp->next.
7. Positions in this program start from 1.
*/
