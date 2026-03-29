#ifndef FRAMESORT_H
#define FRAMESORT_H

#include "frame.h"

void frameSort(Frame* frame);
void frameSortSwapRows(Frame* frame, int row1, int row2);
void frameSortSwapColumns(Frame* frame, int col1, int col2);
void frameSortRowsByColumn(Frame* frame);
void frameSortColumnsByRow(Frame* frame);
void frameSortColumnsByName(Frame* frame);

#endif

