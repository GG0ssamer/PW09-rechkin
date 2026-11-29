#ifndef MATRIXFUNC_H
#define MATRIXFUNC_H
#include <stddef.h>

void col_averages(const double *matptr, size_t rows, size_t cols);          // функция 10: среднее по столбцам (печатает сама)
size_t count_positive(const double *matptr, size_t rows, size_t cols);      // функция 19: количество положительных
int last_negative_indices(const double *matptr, size_t rows, size_t cols,   // функция 24: индексы последнего отрицательного
                          size_t *out_row, size_t *out_col);
#endif