#include <stdio.h>

#include "cell.h"
#include "mesh.h"
#include "file_read.h"
#include "cell_array_init.h"
#include "read_velocity.h"
#include "read_neighbors.h"
#include "read_geometry.h"
#include "bfs.h"
#include "output.h"

int main(void)
{
    Mesh mesh = {0};

    // 1. メッシュ全体の情報を取得
    if (file_read(&mesh) != 0)
    {
        printf("メッシュ情報の取得失敗\n");
        return 1;
    }

    printf("頂点数：%d\n", mesh.nPoints);
    printf("セル数：%d\n", mesh.nCells);
    printf("全面数：%d\n", mesh.nFaces);
    printf("内部面数：%d\n", mesh.nInternalFaces);

    // 2. セル構造体配列の作成・初期化
    Cell *cells = create_cells(mesh.nCells);

    if (cells == NULL)
    {
        printf("配列の作成失敗\n");
        return 1;
    }

    int result = 1;

    // 3. 流速の読み込み
    if (read_velocity(cells, mesh.nCells) != 0)
    {
        printf("流速の読み込み失敗\n");
        goto cleanup;
    }

    // 4. 隣接セル情報の読み込み
    if (read_neighbors(cells, &mesh) != 0)
    {
        printf("隣接セル情報の読み込み失敗\n");
        goto cleanup;
    }

    // 5. セル中心座標の読み込み
    if (read_centers(cells, mesh.nCells) != 0)
    {
        printf("中心座標の読み込み失敗\n");
        goto cleanup;
    }

    // 6. セル体積の読み込み
    if (read_volumes(cells, mesh.nCells) != 0)
    {
        printf("セル体積の読み込み失敗\n");
        goto cleanup;
    }

    // 7. BFSによる低流速領域の探索
    int nRegions = search_regions(cells, mesh.nCells);

    if (nRegions < 0)
    {
        printf("BFSの実行失敗\n");
        goto cleanup;
    }

    // 8. 全セルのデータ出力
    if (output_cells(cells, mesh.nCells) != 0)
    {
        printf("セルデータの出力失敗\n");
        goto cleanup;
    }

    // 9. 連結領域のデータ出力
    if (output_regions(cells, mesh.nCells, nRegions) != 0)
    {
        printf("領域データの出力失敗\n");
        goto cleanup;
    }

    printf("すべての解析が完了しました\n");

    result = 0;

cleanup:

    // 10. メモリ解放
    free_cells(cells, mesh.nCells);

    return result;
}