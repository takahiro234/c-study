#ifndef CELL_ARRAY_H
#define CELL_ARRAY_H

#include "cell.h"

Cell *create_cells(int nCells);

void free_cells(Cell *cells, int nCells);

#endif