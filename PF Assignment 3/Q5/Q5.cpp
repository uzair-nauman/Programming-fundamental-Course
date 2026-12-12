#include <stdio.h>

int main() {
    int n, r, c;

    printf("Enter an odd value for N: ");
    scanf("%d", &n);

    if (n < 3 || n % 2 == 0) {
        printf("Please enter an odd integer >= 3.\n");
        return 1;
    }

    int dim = 2 * n + 1;
    int mid = n;

    for (r = 0; r < dim; r++) {
        for (c = 0; c < dim; c++) {
            if (r == mid || c == mid || r == c || (r + c == dim - 1)) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }

    return 0;
}
