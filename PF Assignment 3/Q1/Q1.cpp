#include <stdio.h>
#include <stdlib.h>

int count_alive_neighbors(int **board, int n, int r, int c) {
    int alive = 0;
    int row, col;

    for (row = r - 1; row <= r + 1; row++) {
        for (col = c - 1; col <= c + 1; col++) {
            if (row == r && col == c) {
                continue;
            }
            if (row >= 0 && row < n && col >= 0 && col < n) {
                if (board[row][col] == 1) {
                    alive++;
                }
            }
        }
    }
    return alive;
}

int main(int argc, char *argv[]) {
    FILE *fp;
    int n, g;
    int **curr_grid, **next_grid;
    int r, c, step, nb;

    if (argc != 2) {
        printf("Usage: %s <input_file>\n", argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Could not open %s\n", argv[1]);
        return 1;
    }

    fscanf(fp, "%d", &n);
    fscanf(fp, "%d", &g);

    curr_grid = (int **)malloc(n * sizeof(int *));
    next_grid = (int **)malloc(n * sizeof(int *));
    for (r = 0; r < n; r++) {
        curr_grid[r] = (int *)malloc(n * sizeof(int));
        next_grid[r] = (int *)malloc(n * sizeof(int));
    }

    for (r = 0; r < n; r++) {
        for (c = 0; c < n; c++) {
            fscanf(fp, "%d", &curr_grid[r][c]);
        }
    }
    fclose(fp);

    for (step = 0; step < g; step++) {
        for (r = 0; r < n; r++) {
            for (c = 0; c < n; c++) {
                nb = count_alive_neighbors(curr_grid, n, r, c);
                if (curr_grid[r][c] == 1) {
                    if (nb < 2 || nb > 3) {
                        next_grid[r][c] = 0;
                    } else {
                        next_grid[r][c] = 1;
                    }
                } else {
                    if (nb == 3) {
                        next_grid[r][c] = 1;
                    } else {
                        next_grid[r][c] = 0;
                    }
                }
            }
        }

        for (r = 0; r < n; r++) {
            for (c = 0; c < n; c++) {
                curr_grid[r][c] = next_grid[r][c];
            }
        }
    }

    for (r = 0; r < n; r++) {
        for (c = 0; c < n; c++) {
            printf("%d ", curr_grid[r][c]);
        }
        printf("\n");
    }

    for (r = 0; r < n; r++) {
        free(curr_grid[r]);
        free(next_grid[r]);
    }
    free(curr_grid);
    free(next_grid);

    return 0;
}
