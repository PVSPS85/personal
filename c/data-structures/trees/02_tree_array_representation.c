#include <stdio.h>

int main() {
    int tree[15] = {10, 20, 30, 40, 50, 0, 60};
    int i;

    printf("Binary Tree using Array:\n");

    for (i = 0; i < 7; i++) {
        printf("%d ", tree[i]);
    }

    printf("\n");

    printf("\nRoot Node: %d", tree[0]);
    printf("\nLeft Child of Root: %d", tree[1]);
    printf("\nRight Child of Root: %d", tree[2]);

    printf("\nLeft Child of 20: %d", tree[3]);
    printf("\nRight Child of 20: %d", tree[4]);

    printf("\n");

    return 0;
}
