#ifndef MESH_H
#define MESH_H

#include "cell.h"

typedef struct
{
    int nPoints;         // 頂点数
    int nCells;          // セル数
    int nFaces;          // 全面数
    int nInternalFaces;  // 内部面数

    int *owner;          // owner配列
    int *neighbour;      // neighbour配列

    Cell *cells;         // Cell構造体の配列

} Mesh;

#endif