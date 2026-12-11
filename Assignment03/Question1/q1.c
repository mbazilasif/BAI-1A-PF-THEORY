//Authro: bazilasif


#include <stdio.h>
#include <stdlib.h>

void free_grid(int **grid, int n) {
    for (int i = 0; i < n; i++) free(grid[i]);
    free(grid);
}

int **make_grid(int n) {
    int **grid = malloc(n * sizeof *grid);
    if (!grid) return NULL;
    for (int i = 0; i < n; i++) {
        grid[i] = malloc(n * sizeof **grid);
        if (!grid[i]) {
            free_grid(grid, i);
            return NULL;
        }
    }
    return grid;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("usage: %s input.txt\n", argv[0]);
        return 1;
    }
    FILE *file = fopen(argv[1], "r");
    if (!file) { printf("cannot open file\n"); return 1; }
    int n, g;
    if (fscanf(file, "%d%d", &n, &g) != 2 || n <= 0 || g < 0) {
        fclose(file); return 1;
    }
    int **curr_grid = make_grid(n);
    int **next_grid = make_grid(n);
    if (!curr_grid || !next_grid) {
        if (curr_grid) free_grid(curr_grid, n);
        if (next_grid) free_grid(next_grid, n);
        fclose(file); return 1;
    }
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (fscanf(file, "%d", &curr_grid[i][j]) != 1 ||
                (curr_grid[i][j] != 0 && curr_grid[i][j] != 1)) {
                free_grid(curr_grid, n); free_grid(next_grid, n);
                fclose(file); return 1;
            }
        }
    }
    fclose(file);
    for (int gen = 0; gen < g; gen++) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                int count = 0;
                // count only neighbors inside the grid
                for (int r = -1; r <= 1; r++) {
                    for (int c = -1; c <= 1; c++) {
                        if (r == 0 && c == 0) continue;
                        int x = i + r, y = j + c;
                        if (x >= 0 && x < n && y >= 0 && y < n)
                            count += curr_grid[x][y];
                    }
                }
                next_grid[i][j] = count == 3 || (curr_grid[i][j] && count == 2);
            }
        }
        // swap grids so every cell updates at the same time
        int **temp = curr_grid;
        curr_grid = next_grid;
        next_grid = temp;
    }
    printf("final grid after %d generations:\n", g);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) printf("%d ", curr_grid[i][j]);
        printf("\n");
    }
    free_grid(curr_grid, n);
    free_grid(next_grid, n);
    return 0;
}//end main
