
#include <stdio.h>
#include <stdlib.h>

struct node {
    int coeff, exp;
    struct node *next;
};

// Create polynomial
struct node* create(int n) {
    struct node *head = NULL, *temp, *newnode;
    int i;

    for (i = 0; i < n; i++) {
        newnode = malloc(sizeof(struct node));

        if (newnode == NULL)
            return head;

        printf("Enter coefficient and exponent: ");
        scanf("%d%d", &newnode->coeff, &newnode->exp);

        newnode->next = NULL;

        if (head == NULL)
            head = temp = newnode;
        else {
            temp->next = newnode;
            temp = newnode;
        }
    }

    return head;
}

// Add two polynomials
struct node* add(struct node *p, struct node *q) {
    struct node *head = NULL, *temp, *newnode;
    int c, e;

    while (p != NULL || q != NULL) {

        if (q == NULL || (p != NULL && p->exp > q->exp)) {
            c = p->coeff;
            e = p->exp;
            p = p->next;
        }
        else if (p == NULL || q->exp > p->exp) {
            c = q->coeff;
            e = q->exp;
            q = q->next;
        }
        else {
            c = p->coeff + q->coeff;
            e = p->exp;
            p = p->next;
            q = q->next;
        }

        if (c == 0)
            continue;

        newnode = malloc(sizeof(struct node));

        if (newnode == NULL)
            return head;

        newnode->coeff = c;
        newnode->exp = e;
        newnode->next = NULL;

        if (head == NULL)
            head = temp = newnode;
        else {
            temp->next = newnode;
            temp = newnode;
        }
    }

    return head;
}

// Display polynomial
void display(struct node *p) {
    while (p != NULL) {
        printf("%dx^%d", p->coeff, p->exp);

        if (p->next != NULL)
            printf(" + ");

        p = p->next;
    }
    printf("\n");
}

// Free memory
void freeList(struct node *p) {
    while (p != NULL) {
        struct node *temp = p;
        p = p->next;
        free(temp);
    }
}

int main() {
    struct node *p1, *p2, *result;
    int n;

    printf("Enter number of terms in P1: ");
    scanf("%d", &n);
    p1 = create(n);

    printf("Enter number of terms in P2: ");
    scanf("%d", &n);
    p2 = create(n);

    printf("\nFirst Polynomial: ");
    display(p1);

    printf("Second Polynomial: ");
    display(p2);

    result = add(p1, p2);

    printf("Addition Result: ");
    if (result == NULL)
        printf("0\n");
    else
        display(result);

    freeList(p1);
    freeList(p2);
    freeList(result);

    return 0;
}

/*
DON'T FORGET:

1. Each node stores coefficient and exponent.
2. Compare exponents of both polynomials.
3. Equal exponents: Add coefficients.
4. Greater exponent: Copy that term.
5. Move to the next node after processing.
6. Input terms in descending exponent order.
7. Skip terms whose resultant coefficient is zero.
8. Free all three linked lists.
*/
