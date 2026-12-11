#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "bfs.h"

int search_regions(Cell *cells, int nCells)
{
    if (cells == NULL || nCells <= 0)
    {
        return -1;
    }

    // データの確認と探索状態の初期化
    for (int i = 0; i < nCells; i++)
    {
        if (!isfinite(cells[i].speed) ||
            cells[i].speed < 0.0 ||
            !isfinite(cells[i].volume) ||
            cells[i].volume <= 0.0 ||
            cells[i].neighbor_count < 0 ||
            (cells[i].neighbor_count > 0 &&
             cells[i].neighbors == NULL))
        {
            return -1;
        }

        for (int j = 0; j < cells[i].neighbor_count; j++)
        {
            int n = cells[i].neighbors[j];

            if (n < 0 || n >= nCells)
            {
                return -1;
            }
        }

        cells[i].visited = 0;
        cells[i].region_id = -1;
    }

    // キューのメモリ確保
    int *queue = calloc(nCells, sizeof(int));

    if (queue == NULL)
    {
        return -1;
    }

    int region_id = 0;

    double total_volume = 0.0;
    double max_volume = 0.0;

    // 全セルを順番に確認
    for (int i = 0; i < nCells; i++)
    {
        // 探索済み、または低流速でなければ飛ばす
        if (cells[i].visited ||
            cells[i].speed >= THRESHOLD)
        {
            continue;
        }

        int head = 0;
        int tail = 0;

        int cell_count = 0;
        double region_volume = 0.0;

        // 探索開始セルをキューに追加
        queue[tail++] = i;

        cells[i].visited = 1;
        cells[i].region_id = region_id;

        // BFS開始
        while (head < tail)
        {
            int current = queue[head++];

            // セル体積を加算
            region_volume += cells[current].volume;

            cell_count++;

            // 隣接セルを順番に確認
            for (int j = 0;
                 j < cells[current].neighbor_count;
                 j++)
            {
                int next = cells[current].neighbors[j];

                // 未探索かつ低流速の場合
                if (!cells[next].visited &&
                    cells[next].speed < THRESHOLD)
                {
                    queue[tail++] = next;

                    cells[next].visited = 1;

                    cells[next].region_id = region_id;
                }
            }
        }

        // 全低流速領域の体積を加算
        total_volume += region_volume;

        // 最大連結領域の体積を更新
        if (region_volume > max_volume)
        {
            max_volume = region_volume;
        }

        // 領域ごとの結果を表示
        printf("領域番号：%d\n", region_id);

        printf("セル数：%d\n", cell_count);

        printf("領域体積：%.10e m^3\n",
               region_volume);

        printf("領域体積：%.6f mm^3\n\n",
               region_volume * 1e9);

        region_id++;
    }

    // 全体の結果
    printf("連結領域数：%d\n", region_id);

    printf("低流速領域の合計体積：%.6f mm^3\n",
           total_volume * 1e9);

    printf("最大連結領域の体積：%.6f mm^3\n",
           max_volume * 1e9);

    free(queue);

    return region_id;
}
