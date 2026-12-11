#include <stdio.h>

#define ROWS 5
#define COLS 5
#define THRESHOLD 0.05  // m/s (illustrative value; not clinical)

// Example velocities, m/s (not patient data)
const double speed[ROWS][COLS] = {
    {0.12, 0.11, 0.10, 0.14, 0.13},
    {0.10, 0.02, 0.03, 0.15, 0.12},
    {0.13, 0.01, 0.04, 0.16, 0.11},
    {0.12, 0.14, 0.03, 0.13, 0.02},
    {0.15, 0.12, 0.13, 0.11, 0.01}
};

// Example cell volumes, mm^3. Here each cell has volume 1 mm^3.
const double cell_volume[ROWS][COLS] = {
    {1,1,1,1,1}, {1,1,1,1,1}, {1,1,1,1,1},
    {1,1,1,1,1}, {1,1,1,1,1}
};

int visited[ROWS][COLS] = {0};
int region_id[ROWS][COLS] = {0};

typedef struct { int row, col; } Cell;
Cell queue[ROWS * COLS];
const int dr[4] = {-1, 1, 0, 0};  //*
const int dc[4] = {0, 0, -1, 1};  //*

double bfs(int start_r, int start_c, int id) {
    int head = 0, tail = 0;
    double volume = 0.0;
    visited[start_r][start_c] = 1;
    region_id[start_r][start_c] = id;
    queue[tail++] = (Cell){start_r, start_c};

    while (head < tail) {
        Cell current = queue[head++];
        volume += cell_volume[current.row][current.col];
        for (int k = 0; k < 4; k++) {
            int nr = current.row + dr[k]; //*
            int nc = current.col + dc[k]; //*
            if (nr < 0 || nr >= ROWS || nc < 0 || nc >= COLS) continue;
            if (visited[nr][nc] || speed[nr][nc] >= THRESHOLD) continue;
            visited[nr][nc] = 1;
            region_id[nr][nc] = id;
            queue[tail++] = (Cell){nr, nc};
        }
    }
    return volume;
}

int main(void) {
    int count = 0;
    double total_volume = 0.0, max_volume = 0.0;
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            if (visited[r][c] || speed[r][c] >= THRESHOLD) continue;
            double v = bfs(r, c, ++count);
            printf("Region %d: %.1f mm^3\n", count, v);
            total_volume += v;
            if (v > max_volume) max_volume = v;
        }
    }
    printf("Total low-velocity volume: %.1f mm^3\n", total_volume);
    printf("Largest connected volume: %.1f mm^3\n", max_volume);
    printf("Connected regions: %d\n", count);
    printf("Largest-region share: %.1f%%\n", total_volume > 0 ? max_volume / total_volume * 100 : 0);
    printf("Region ID map (0 = not low velocity):\n");
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) printf("%2d ", region_id[r][c]);
        putchar('\n');
    }
    return 0;
}
