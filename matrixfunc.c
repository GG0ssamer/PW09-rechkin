#include <stdio.h>
#include "matrixfunc.h"

void column_averages(const int *matptr, size_t rows, size_t cols)
{
    size_t i;
    size_t j;

    if (matptr == NULL || rows == 0 || cols == 0) {
        printf("Матрица не задана.\n");
        return;
    }

    printf("Среднее арифметическое элементов столбцов:\n");
    for (j = 0; j < cols; ++j) {
        double sum = 0.0;

        for (i = 0; i < rows; ++i) {
            sum += *(matptr + i * cols + j);
        }

        printf("Столбец %zu: %.3f\n", j, sum / (double)rows);
    }
}

size_t count_positive(const int *matptr, size_t rows, size_t cols)
{
    size_t i;
    size_t j;
    size_t count = 0;

    if (matptr == NULL || rows == 0 || cols == 0) {
        return 0;
    }

    for (i = 0; i < rows; ++i) {
        for (j = 0; j < cols; ++j) {
            if (*(matptr + i * cols + j) > 0) {
                ++count;
            }
        }
    }

    return count;
}

int find_last_negative(const int *matptr, size_t rows, size_t cols,
                       size_t *found_row, size_t *found_col)
{
    size_t i;
    size_t j;
    int found = 0;

    if (matptr == NULL || rows == 0 || cols == 0 ||
        found_row == NULL || found_col == NULL) {
        return -1;
    }

    /* Обход слева направо и сверху вниз: сохраняем последние найденные индексы. */
    for (i = 0; i < rows; ++i) {
        for (j = 0; j < cols; ++j) {
            if (*(matptr + i * cols + j) < 0) {
                *found_row = i;
                *found_col = j;
                found = 1;
            }
        }
    }

    return found ? 0 : -1;
}
