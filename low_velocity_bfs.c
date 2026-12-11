#include "cell.h"
#include "bfs.h"
#include "config.h"

double bfs(Cell *cells, int start,int region_id, int *queue)
{
    int head = 0,tail = 0;
    double volume = 0.0;

    // 最初のセルの初期化
    cells[start].region_id = region_id;
    cells[start].visited = 1;

    queue[tail++] = start;

    // BFSによる探索
    while (head < tail)
    {
        int current = queue[head++];

        // セル体積の加算
        volume += cells[current].volume;

        // 隣接セルの探索
        for (int i = 0;i < cells[current].neighbor_count;i++)
        {
            int next = cells[current].neighbors[i];

            // 探索対象外のセルを除外
            if (cells[next].visited||cells[next].speed >= THRESHOLD)
            {
                continue;
            }

            // 隣接セルの情報を更新
            cells[next].visited = 1;
            cells[next].region_id = region_id;

            // キューに追加
            queue[tail++] = next;
        }
    }

    return volume;
}