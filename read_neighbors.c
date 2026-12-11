#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "read_neighbors.h"


// owner・neighbourファイルを読み込む関数
static int read_label_list(const char *path,
                           int *data,
                           int expected_count)
{
    FILE *fp = fopen(path, "r");

    if (fp == NULL)
    {
        perror(path);
        return -1;
    }

    char line[4096];
    char bracket;

    int count;
    int found = 0;

    // FoamFileヘッダの終了位置を探す
    while (fgets(line, sizeof(line), fp) != NULL)
    {
        if (strchr(line, '}') != NULL)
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

    // コメントと空白を飛ばす
    int ch;

    while ((ch = fgetc(fp)) != EOF)
    {
        if (isspace((unsigned char)ch))
        {
            continue;
        }

        if (ch == '/')
        {
            int next = fgetc(fp);

            if (next == '/')
            {
                while ((ch = fgetc(fp)) != EOF
                       && ch != '\n')
                {
                }

                continue;
            }

            fclose(fp);
            return -1;
        }

        ungetc(ch, fp);
        break;
    }

    // データ数と開始括弧を取得
    if (fscanf(fp, "%d %c", &count, &bracket) != 2
        || bracket != '(')
    {
        printf("リスト形式が不正です：%s\n", path);

        fclose(fp);
        return -1;
    }

    // データ数の確認
    if (count != expected_count)
    {
        printf("データ数が一致しません\n");

        printf("期待値：%d 実際：%d\n",
               expected_count, count);

        fclose(fp);
        return -1;
    }

    // セル番号を配列に格納
    for (int i = 0; i < count; i++)
    {
        if (fscanf(fp, "%d", &data[i]) != 1)
        {
            printf("データ%dの読み込み失敗\n", i);

            fclose(fp);
            return -1;
        }
    }

    // 終了括弧の確認
    if (fscanf(fp, " %c", &bracket) != 1
        || bracket != ')')
    {
        printf("終了括弧が不正です\n");

        fclose(fp);
        return -1;
    }

    fclose(fp);

    printf("読み込み成功：%s\n", path);
    printf("データ数：%d\n", count);

    return 0;
}


// 隣接セル情報を構築する関数
int read_neighbors(Cell *cells, const Mesh *mesh)
{
    if (cells == NULL || mesh == NULL)
    {
        return -1;
    }

    int nCells = mesh->nCells;
    int nFaces = mesh->nFaces;
    int nInternalFaces = mesh->nInternalFaces;

    // メッシュ情報の確認
    if (nCells <= 0 ||
        nFaces <= 0 ||
        nInternalFaces < 0 ||
        nInternalFaces > nFaces)
    {
        return -1;
    }

    char owner_path[4096];
    char neighbour_path[4096];

    // ファイルパスの入力
    printf("ownerファイルのパスを入力してください\n");

    if (scanf("%4095s", owner_path) != 1)
    {
        return -1;
    }

    printf("neighbourファイルのパスを入力してください\n");

    if (scanf("%4095s", neighbour_path) != 1)
    {
        return -1;
    }

    int result = -1;

    // owner配列のメモリ確保
    int *owner = calloc(nFaces, sizeof(int));

    // neighbour配列のメモリ確保
    int *neighbour = calloc(
        nInternalFaces > 0 ? nInternalFaces : 1,
        sizeof(int));

    // 隣接セルの格納位置を管理する配列
    int *index = calloc(nCells, sizeof(int));

    if (owner == NULL ||
        neighbour == NULL ||
        index == NULL)
    {
        printf("メモリ確保失敗\n");

        goto cleanup;
    }

    // ownerファイルの読み込み
    if (read_label_list(owner_path,
                        owner, nFaces) != 0)
    {
        printf("ownerの読み込み失敗\n");

        goto cleanup;
    }

    // neighbourファイルの読み込み
    if (read_label_list(neighbour_path,
                        neighbour, nInternalFaces) != 0)
    {
        printf("neighbourの読み込み失敗\n");

        goto cleanup;
    }

    // ownerのセル番号を確認
    for (int i = 0; i < nFaces; i++)
    {
        if (owner[i] < 0 || owner[i] >= nCells)
        {
            printf("ownerのセル番号が不正です\n");

            goto cleanup;
        }
    }

    // neighbourのセル番号を確認
    for (int i = 0; i < nInternalFaces; i++)
    {
        if (neighbour[i] < 0 ||
            neighbour[i] >= nCells ||
            owner[i] == neighbour[i])
        {
            printf("内部面%dのセル番号が不正です\n", i);

            goto cleanup;
        }
    }

    // 隣接セル情報を初期化
    for (int i = 0; i < nCells; i++)
    {
        free(cells[i].neighbors);

        cells[i].neighbors = NULL;
        cells[i].neighbor_count = 0;
    }

    // 第1段階：隣接セルの個数を数える
    for (int i = 0; i < nInternalFaces; i++)
    {
        int a = owner[i];
        int b = neighbour[i];

        cells[a].neighbor_count++;
        cells[b].neighbor_count++;
    }

    // 第2段階：隣接セル配列のメモリ確保
    for (int i = 0; i < nCells; i++)
    {
        int count = cells[i].neighbor_count;

        if (count > 0)
        {
            cells[i].neighbors =
                calloc(count, sizeof(int));

            if (cells[i].neighbors == NULL)
            {
                printf("隣接セル配列の確保失敗\n");

                goto cleanup;
            }
        }
    }

    // 第3段階：隣接セル番号を格納
    for (int i = 0; i < nInternalFaces; i++)
    {
        int a = owner[i];
        int b = neighbour[i];

        cells[a].neighbors[index[a]] = b;
        index[a]++;

        cells[b].neighbors[index[b]] = a;
        index[b]++;
    }

    // 読み込み結果の確認
    printf("\n隣接セル情報\n");

    for (int i = 0; i < nCells; i++)
    {
        printf("セル%d：隣接セル数 %d\n",
               i, cells[i].neighbor_count);

        printf("隣接セル番号：");

        for (int j = 0;
             j < cells[i].neighbor_count;
             j++)
        {
            printf("%d ", cells[i].neighbors[j]);
        }

        printf("\n");
    }

    printf("\n隣接セル情報の構築成功\n");

    result = 0;

cleanup:

    // 失敗した場合は隣接セル配列も解放
    if (result != 0)
    {
        for (int i = 0; i < nCells; i++)
        {
            free(cells[i].neighbors);

            cells[i].neighbors = NULL;
            cells[i].neighbor_count = 0;
        }
    }

    // 一時的に使用した配列を解放
    free(owner);
    free(neighbour);
    free(index);

    return result;
}