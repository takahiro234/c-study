#ifndef OUTPUT_H
#define OUTPUT_H

#include "cell.h"

int output_cells(const Cell *cells, int nCells);

int output_regions(const Cell *cells, int nCells,
                   int nRegions);

#endif
