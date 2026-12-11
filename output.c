#include <stdio.h>
#include <stdlib.h>
#include "output.h"
#include "bfs.h"

int output_cells(const Cell *cells, int nCells)
{
    if (cells == NULL || nCells <= 0)
    {
        return -1;
    }

    FILE *fp = fopen("cells.csv", "w");

    if (fp == NULL)
    {
        perror("fopen");
        return -1;
    }

    // CSVの見出し
    fprintf(fp,
        "id,speed_m_s,x_m,y_m,z_m,"
        "volume_m3,volume_mm3,"
        "neighbor_count,visited,region_id\n");

    // 各セルの情報を出力
    for (int i = 0; i < nCells; i++)
    {
        fprintf(fp,
            "%d,%.15g,%.15g,%.15g,%.15g,"
            "%.15g,%.15g,%d,%d,%d\n",

            cells[i].id,
            cells[i].speed,
            cells[i].x,
            cells[i].y,
            cells[i].z,
            cells[i].volume,
            cells[i].volume * 1e9,
            cells[i].neighbor_count,
            cells[i].visited,
            cells[i].region_id);
    }

    int error = ferror(fp);

    if (fclose(fp) != 0 || error)
    {
        return -1;
    }

    printf("cells.csvを出力しました\n");

    return 0;
}
int output_regions(const Cell *cells, int nCells,
                   int nRegions)
{
    if (cells == NULL || nCells <= 0 ||
        nRegions < 0 || nRegions > nCells)
    {
        return -1;
    }

    int result = -1;

    int size = nRegions > 0 ? nRegions : 1;

    // 領域ごとの体積を管理する配列
    double *volume = calloc(size, sizeof(double));

    // 領域ごとのセル数を管理する配列
    int *count = calloc(size, sizeof(int));

    if (volume == NULL || count == NULL)
    {
        goto cleanup;
    }

    double total_volume = 0.0;
    double low_volume = 0.0;
    double max_volume = 0.0;

    int low_count = 0;

    // 各セルの情報を集計
    for (int i = 0; i < nCells; i++)
    {
        total_volume += cells[i].volume;

        int r = cells[i].region_id;

        if (r == -1)
        {
            continue;
        }

        if (r < 0 || r >= nRegions)
        {
            goto cleanup;
        }

        volume[r] += cells[i].volume;

        count[r]++;

        low_volume += cells[i].volume;

        low_count++;
    }

    // 領域ごとの結果を出力
    FILE *fp = fopen("regions.csv", "w");

    if (fp == NULL)
    {
        goto cleanup;
    }

    fprintf(fp,
        "region_id,cell_count,volume_m3,volume_mm3\n");

    for (int r = 0; r < nRegions; r++)
    {
        fprintf(fp, "%d,%d,%.15g,%.15g\n",
                r,
                count[r],
                volume[r],
                volume[r] * 1e9);

        if (volume[r] > max_volume)
        {
            max_volume = volume[r];
        }
    }

    int error = ferror(fp);

    if (fclose(fp) != 0 || error)
    {
        goto cleanup;
    }

    // 全体の解析結果を出力
    fp = fopen("summary.csv", "w");

    if (fp == NULL)
    {
        goto cleanup;
    }

    double ratio = 0.0;

    if (total_volume > 0.0)
    {
        ratio = low_volume / total_volume * 100.0;
    }

    fprintf(fp, "item,value\n");

    fprintf(fp, "threshold_m_s,%.15g\n",
            THRESHOLD);

    fprintf(fp, "total_cells,%d\n", nCells);

    fprintf(fp, "low_velocity_cells,%d\n", low_count);

    fprintf(fp, "region_count,%d\n", nRegions);

    fprintf(fp, "total_volume_mm3,%.15g\n",
            total_volume * 1e9);

    fprintf(fp, "low_velocity_volume_mm3,%.15g\n",
            low_volume * 1e9);

    fprintf(fp, "max_region_volume_mm3,%.15g\n",
            max_volume * 1e9);

    fprintf(fp, "low_velocity_volume_ratio_percent,%.15g\n",
            ratio);

    error = ferror(fp);

    if (fclose(fp) != 0 || error)
    {
        goto cleanup;
    }

    printf("regions.csvを出力しました\n");
    printf("summary.csvを出力しました\n");

    result = 0;

cleanup:

    free(volume);
    free(count);

    return result;
}