#include <stdio.h>

#define N 4

int grid[N][N] = {
    {1, 1, 0, 0},
    {1, 0, 0, 0},
    {0, 1, 1, 0},
    {0, 0, 0, 1}
};

int size[20];   // size[id] = number of cells in island "id"

// mark one island with its id and return its size
int dfs(int r, int c, int id) {
    if (r < 0 || r >= N || c < 0 || c >= N || grid[r][c] != 1)
        return 0;

    grid[r][c] = id;

    return 1 + dfs(r - 1, c, id)    // up
             + dfs(r + 1, c, id)    // down
             + dfs(r, c - 1, id)    // left
             + dfs(r, c + 1, id);   // right
}

// island id at (r, c); 0 if water or outside the grid
int get(int r, int c) {
    if (r < 0 || r >= N || c < 0 || c >= N)
        return 0;
    return grid[r][c];
}

int main(void) {
    int best = 0;
    int id = 2;     // 0 and 1 are already used in the grid

    // Step 1: label every island
    for (int r = 0; r < N; r++) {
        for (int c = 0; c < N; c++) {
            if (grid[r][c] == 1) {
                size[id] = dfs(r, c, id);
                if (size[id] > best)
                    best = size[id];
                id++;
            }
        }
    }

    // Step 2: try changing each 0 into 1
    for (int r = 0; r < N; r++) {
        for (int c = 0; c < N; c++) {
            if (grid[r][c] != 0)
                continue;

            int up    = get(r - 1, c);
            int down  = get(r + 1, c);
            int left  = get(r, c - 1);
            int right = get(r, c + 1);
            int total = 1;   // the flipped cell

            if (up)
                total += size[up];
            if (down && down != up)
                total += size[down];
            if (left && left != up && left != down)
                total += size[left];
            if (right && right != up && right != down && right != left)
                total += size[right];

            if (total > best)
                best = total;
        }
    }

    printf("Largest island = %d\n", best);
    return 0;
}