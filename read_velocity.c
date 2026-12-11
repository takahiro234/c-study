#include <stdio.h>
#include <string.h>
#include <math.h>
#include "read_velocity.h"

int read_velocity(Cell *cells, int nCells)
{
    FILE *fp;

    char fname[4096];
    char word[256];
    char type[256];
    char list_type[256];
    char bracket;

    int count;
    int found = 0;

    double ux, uy, uz;

    if (cells == NULL || nCells <= 0)
    {
        return -1;
    }

    printf("Uファイルのパスを入力してください\n");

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

    // internalFieldを単語単位で探す
    while (fscanf(fp, "%255s", word) == 1)
    {
        if (strcmp(word, "internalField") == 0)
        {
            found = 1;
            break;
        }
    }

    if (!found)
    {
        fclose(fp);
        return -1;
    }

    // uniformかnonuniformかを取得
    if (fscanf(fp, "%255s", type) != 1)
    {
        fclose(fp);
        return -1;
    }

    // 全セルで同じ流速の場合
    if (strcmp(type, "uniform") == 0)
    {
        if (fscanf(fp, " ( %lf %lf %lf %c",
                   &ux, &uy, &uz, &bracket) != 4
            || bracket != ')')
        {
            fclose(fp);
            return -1;
        }

        double speed = hypot(hypot(ux, uy), uz);

        if (!isfinite(speed))
        {
            fclose(fp);
            return -1;
        }

        for (int i = 0; i < nCells; i++)
        {
            cells[i].speed = speed;
        }
    }

    // セルごとに流速が異なる場合
    else if (strcmp(type, "nonuniform") == 0)
    {
        if (fscanf(fp, "%255s %d %c",
                   list_type, &count, &bracket) != 3
            || strcmp(list_type, "List<vector>") != 0
            || count != nCells
            || bracket != '(')
        {
            printf("データ形式またはセル数が不正です\n");

            fclose(fp);
            return -1;
        }

        for (int i = 0; i < nCells; i++)
        {
            if (fscanf(fp, " ( %lf %lf %lf %c",
                       &ux, &uy, &uz, &bracket) != 4
                || bracket != ')')
            {
                printf("セル%dの読み込み失敗\n", i);

                fclose(fp);
                return -1;
            }

            cells[i].speed = hypot(hypot(ux, uy), uz);

            if (!isfinite(cells[i].speed))
            {
                fclose(fp);
                return -1;
            }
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

    // セミコロンの確認
    if (fscanf(fp, " %c", &bracket) != 1
        || bracket != ';')
    {
        fclose(fp);
        return -1;
    }

    fclose(fp);

    // 読み込み結果の確認
    for (int i = 0; i < nCells; i++)
    {
        printf("セル%d：流速 %.6f m/s\n",
               i, cells[i].speed);
    }

    return 0;
}