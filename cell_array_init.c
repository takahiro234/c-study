#include <stdio.h>
#include <stdlib.h>
#include "cell_array_init.h"

Cell *create_cells(int nCells)
{
    if (nCells <= 0)
    {
        return NULL;
    }

    // メモリの確保
    Cell *cells = calloc(nCells, sizeof(Cell));

    if (cells == NULL)
    {
        printf("メモリ確保に失敗しました\n");
        return NULL;
    }

    // 各セルの初期化
    for (int i = 0; i < nCells; i++)
    {
        cells[i].id = i;
        cells[i].speed = 0.0;

        cells[i].x = 0.0;
        cells[i].y = 0.0;
        cells[i].z = 0.0;

        cells[i].volume = 0.0;

        cells[i].neighbor_count = 0;
        cells[i].neighbors = NULL;

        cells[i].visited = 0;
        cells[i].region_id = -1;
    }

    return cells;
}

void free_cells(Cell *cells, int nCells)
{
    if (cells == NULL)
    {
        return;
    }

    for (int i = 0; i < nCells; i++)
    {
        free(cells[i].neighbors);
    }

    free(cells);
}