
#include <stdio.h>
#include <stdlib.h>

struct node {
    int row, col, value;
    struct node *next;
};

int main() {
    struct node *head = NULL, *temp, *newnode;
    int a[10][10], r, c, i, j;

    printf("Enter rows and columns: ");
    scanf("%d%d", &r, &c);

    printf("Enter matrix elements:\n");

    for (i = 0; i < r; i++) {
        for (j = 0; j < c; j++) {
            scanf("%d", &a[i][j]);
        }
    }

    // Store only non-zero elements
    for (i = 0; i < r; i++) {
        for (j = 0; j < c; j++) {

            if (a[i][j] != 0) {

                newnode = malloc(sizeof(struct node));

                if (newnode == NULL)
                    return 1;

                newnode->row = i + 1;
                newnode->col = j + 1;
                newnode->value = a[i][j];
                newnode->next = NULL;

                if (head == NULL)
                    head = temp = newnode;
                else {
                    temp->next = newnode;
                    temp = newnode;
                }
            }
        }
    }

    // Display sparse matrix representation
    printf("\nRow\tColumn\tValue\n");

    temp = head;

    while (temp != NULL) {
        printf("%d\t%d\t%d\n",
               temp->row,
               temp->col,
               temp->value);

        temp = temp->next;
    }

    // Free allocated memory
    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }

    return 0;
}

/*
DON'T FORGET:

1. Sparse matrix contains mostly zero elements.
2. Store only non-zero elements.
3. Each node stores row, column and value.
4. a[i][j] != 0 checks non-zero elements.
5. i + 1 and j + 1 give 1-based positions.
6. Zero elements are not stored.
7. malloc() allocates memory dynamically.
8. Use free() to release allocated memory.
*/
