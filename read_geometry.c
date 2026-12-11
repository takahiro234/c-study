#include <stdio.h>
#include <string.h>
#include <math.h>
#include "read_geometry.h"

static int find_internal_field(FILE *fp)
{
    char word[256];

    while (fscanf(fp, "%255s", word) == 1)
    {
        if (strcmp(word, "internalField") == 0)
        {
            return 0;
        }
    }

    return -1;
}
int read_centers(Cell *cells, int nCells)
{
    FILE *fp;
    char fname[4096];
    char type[256];
    char list_type[256];
    char bracket;

    int count;

    double x, y, z;

    if (cells == NULL || nCells <= 0)
    {
        return -1;
    }

    printf("Cファイルのパスを入力してください\n");

    if (scanf("%4095s", fname) != 1)
    {
        return -1;
    }

    fp = fopen(fname, "r");

    if (fp == NULL)
    {
        perror("fopen");
        return -1;
    }

    if (find_internal_field(fp) != 0)
    {
        fclose(fp);
        return -1;
    }

    if (fscanf(fp, "%255s", type) != 1)
    {
        fclose(fp);
        return -1;
    }

    // 全セルで同じ座標が指定されている場合
    if (strcmp(type, "uniform") == 0)
    {
        if (fscanf(fp, " ( %lf %lf %lf %c",
                   &x, &y, &z, &bracket) != 4
            || bracket != ')'
            || !isfinite(x)
            || !isfinite(y)
            || !isfinite(z))
        {
            fclose(fp);
            return -1;
        }

        for (int i = 0; i < nCells; i++)
        {
            cells[i].x = x;
            cells[i].y = y;
            cells[i].z = z;
        }
    }

    // セルごとに座標が異なる場合
    else if (strcmp(type, "nonuniform") == 0)
    {
        if (fscanf(fp, "%255s %d %c",
                   list_type, &count, &bracket) != 3
            || strcmp(list_type, "List<vector>") != 0
            || count != nCells
            || bracket != '(')
        {
            fclose(fp);
            return -1;
        }

        for (int i = 0; i < nCells; i++)
        {
            if (fscanf(fp, " ( %lf %lf %lf %c",
                       &x, &y, &z, &bracket) != 4
                || bracket != ')'
                || !isfinite(x)
                || !isfinite(y)
                || !isfinite(z))
            {
                fclose(fp);
                return -1;
            }

            cells[i].x = x;
            cells[i].y = y;
            cells[i].z = z;
        }

        if (fscanf(fp, " %c", &bracket) != 1
            || bracket != ')')
        {
            fclose(fp);
            return -1;
        }
    }

    else
    {
        fclose(fp);
        return -1;
    }

    fclose(fp);

    return 0;
}
int read_volumes(Cell *cells, int nCells)
{
    FILE *fp;
    char fname[4096];
    char type[256];
    char list_type[256];
    char bracket;

    int count;

    double volume;

    if (cells == NULL || nCells <= 0)
    {
        return -1;
    }

    printf("Vファイルのパスを入力してください\n");

    if (scanf("%4095s", fname) != 1)
    {
        return -1;
    }

    fp = fopen(fname, "r");

    if (fp == NULL)
    {
        perror("fopen");
        return -1;
    }

    if (find_internal_field(fp) != 0)
    {
        fclose(fp);
        return -1;
    }

    if (fscanf(fp, "%255s", type) != 1)
    {
        fclose(fp);
        return -1;
    }

    // 全セルの体積が同じ場合
    if (strcmp(type, "uniform") == 0)
    {
        if (fscanf(fp, "%lf", &volume) != 1
            || !isfinite(volume)
            || volume <= 0.0)
        {
            fclose(fp);
            return -1;
        }

        for (int i = 0; i < nCells; i++)
        {
            cells[i].volume = volume;
        }
    }

    // セルごとに体積が異なる場合
    else if (strcmp(type, "nonuniform") == 0)
    {
        if (fscanf(fp, "%255s %d %c",
                   list_type, &count, &bracket) != 3
            || strcmp(list_type, "List<scalar>") != 0
            || count != nCells
            || bracket != '(')
        {
            fclose(fp);
            return -1;
        }

        for (int i = 0; i < nCells; i++)
        {
            if (fscanf(fp, "%lf", &volume) != 1
                || !isfinite(volume)
                || volume <= 0.0)
            {
                fclose(fp);
                return -1;
            }

            cells[i].volume = volume;
        }

        if (fscanf(fp, " %c", &bracket) != 1
            || bracket != ')')
        {
            fclose(fp);
            return -1;
        }
    }

    else
    {
        fclose(fp);
        return -1;
    }

    fclose(fp);

    return 0;
}