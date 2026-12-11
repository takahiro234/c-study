#ifndef cell_h
#define cell_h

typedef struct
{
    int id;              // セル番号→owner,neighourから取得

    double speed;        // 流速の大きさ→Uから取得

    double x;            // セル中心のx座標→わからん
    double y;            // セル中心のy座標→わからん
    double z;            // セル中心のz座標→わからん

    double volume;       // セル体積→わからん

    int neighbor_count;  // 隣接セルの個数→owner,neigbourから取得
    int *neighbors;      // 隣接セル番号の配列へのポインタ→owner,neigbourから取得

    int visited;         // 探索済みかどうか→bfsによってかわる
    int region_id;       // 所属する連結領域の番号→bfsによってかわる

} Cell;

#endif