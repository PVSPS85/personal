
#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    struct node *next;
};

struct node *front = NULL, *rear = NULL;

// ENQUEUE operation
void enqueue(int x) {
    struct node *newnode = malloc(sizeof(struct node));

    if (newnode == NULL) {
        printf("Queue Overflow\n");
        return;
    }

    newnode->data = x;
    newnode->next = NULL;

    if (rear == NULL) {
        front = rear = newnode;
    }
    else {
        rear->next = newnode;
        rear = newnode;
    }

    printf("%d inserted\n", x);
}

// DEQUEUE operation
void dequeue() {
    struct node *temp;

    if (front == NULL) {
        printf("Queue Underflow\n");
        return;
    }

    temp = front;
    printf("Deleted: %d\n", front->data);

    front = front->next;

    if (front == NULL)
        rear = NULL;

    free(temp);
}

// PEEK operation
void peek() {
    if (front == NULL)
        printf("Queue is Empty\n");
    else
        printf("Front Element: %d\n", front->data);
}

// DISPLAY operation
void display() {
    struct node *temp = front;

    if (front == NULL) {
        printf("Queue is Empty\n");
        return;
    }

    printf("Queue: ");

    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }

    printf("NULL\n");
}

int main() {
    int choice, x;

    do {
        printf("\n1. ENQUEUE");
        printf("\n2. DEQUEUE");
        printf("\n3. PEEK");
        printf("\n4. DISPLAY");
        printf("\n5. EXIT");

        printf("\nEnter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter element: ");
                scanf("%d", &x);
                enqueue(x);
                break;

            case 2:
                dequeue();
                break;

            case 3:
                peek();
                break;

            case 4:
                display();
                break;

            case 5:
                printf("Exiting...");
                break;

            default:
                printf("Invalid Choice\n");
        }

    } while (choice != 5);

    // Free remaining nodes
    while (front != NULL) {
        struct node *temp = front;
        front = front->next;
        free(temp);
    }

    rear = NULL;

    return 0;
}

/*
DON'T FORGET:

1. Queue follows FIFO.
2. FRONT points to the first node.
3. REAR points to the last node.
4. ENQUEUE inserts at REAR.
5. DEQUEUE deletes at FRONT.
6. FRONT == NULL means queue is empty.
7. When deleting the last node,
   set REAR = NULL also.
8. Use free() to release deleted memory.
*/
