#include "matrixfunc.h"
#include <stdio.h>

void col_averages(const double *matptr, size_t rows, size_t cols){          // функция 10: среднее по каждому столбцу
    for (size_t j = 0; j < cols; j++){
        double sum = 0.0;
        for (size_t i = 0; i < rows; i++) sum += *(matptr + i * cols + j);
        printf("Column %zu average: %.6f\n", j, sum / (double)rows);
    }
}

size_t count_positive(const double *matptr, size_t rows, size_t cols){      // функция 19: количество положительных
    size_t count = 0;
    size_t total = rows * cols;
    for (size_t k = 0; k < total; k++){
        if (*(matptr + k) > 0.0) count++;
    }
    return count;
}

int last_negative_indices(const double *matptr, size_t rows, size_t cols,   // функция 24: индексы последнего отрицательного
                          size_t *out_row, size_t *out_col){
    int found = 0;
    size_t lr = 0, lc = 0;
    for (size_t i = 0; i < rows; i++){
        for (size_t j = 0; j < cols; j++){
            if (*(matptr + i * cols + j) < 0.0){
                found = 1;
                lr = i;
                lc = j;
            }
        }
    }
    if (found){
        *out_row = lr;
        *out_col = lc;
        return 0;
    }
    return -1;
}