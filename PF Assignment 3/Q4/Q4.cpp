#include <stdio.h>

int main() {
    int n, r, c;

    printf("Enter an odd value for N: ");
    scanf("%d", &n);

    if (n < 3 || n % 2 == 0) {
        printf("Please enter an odd integer >= 3.\n");
        return 1;
    }

    int center = n;
    int width = 2 * n + 1;
    int slope_rows = n;
    int total_rows = n + (n / 2) + 1;

    for (r = 0; r < total_rows; r++) {
        for (c = 0; c < width; c++) {
            if (r == 0 && c == center) {
                printf("*");
            } else if (r > 0 && r < slope_rows && (c == center - r || c == center + r)) {
                printf("*");
            } else if (r >= slope_rows && r < total_rows - 1 && (c == 0 || c == width - 1)) {
                printf("*");
            } else if (r == total_rows - 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }

    return 0;
}
