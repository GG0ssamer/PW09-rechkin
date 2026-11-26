#ifndef MATRIXFUNC_H
#define MATRIXFUNC_H

#include <stddef.h>

/* Функция 10: среднее арифметическое элементов каждого столбца. */
void column_averages(const int *matptr, size_t rows, size_t cols);

/* Функция 19: количество положительных элементов матрицы. */
size_t count_positive(const int *matptr, size_t rows, size_t cols);

/* Функция 24: индексы последнего отрицательного элемента при обходе по строкам.
   Возвращает 0, если элемент найден, и -1, если отрицательных элементов нет. */
int find_last_negative(const int *matptr, size_t rows, size_t cols,
                       size_t *found_row, size_t *found_col);

#endif
