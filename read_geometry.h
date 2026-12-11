#ifndef READ_GEOMETRY_H
#define READ_GEOMETRY_H

#include "cell.h"

int read_centers(Cell *cells, int nCells);

int read_volumes(Cell *cells, int nCells);

#endif