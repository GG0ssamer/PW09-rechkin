#include <stdio.h>
#include "matrixfunc.h" // прототипы

#define MAX_ROWS 100
#define MAX_COLS 100


int main(void){
    
    double matrix[MAX_ROWS * MAX_COLS];
    size_t rows = 0, cols = 0;
    printf("ПРАКТИЧЕСКАЯ РАБОТА №9. Многомерные массивы (вариант 3: функции 10, 19, 24)\n");
    printf("a.  задать размеры матрицы (строки, столбцы)\n");
    printf("b.  заполнить матрицу\n");
    printf("c.  показать матрицу (значения и адреса)\n");
    printf("d.  вычисление сред. арифм. каждого столбца матрицы (функция 10)\n");
    printf("e.  подсчёт положительных элементов (функция 19)\n");
    printf("f.  индекс последнего отрицательного (функция 24)\n");
    printf("g.  выход\n");
    while (1){  // цикл меню
        printf("\nопция: ");
        char choice;
        int rc = scanf(" %c", &choice);
        if (rc != 1) break;
        switch (choice){
            case 'a':{  // задать размер
                size_t r, c;
                printf("введите строки и столбцы (max %d x %d): ", MAX_ROWS, MAX_COLS);
                if (scanf("%zu %zu", &r, &c) != 2){
                    printf("инвалидный ввод\n");
                    break;
                }
    
                if (r == 0 || c == 0 || r > MAX_ROWS || c > MAX_COLS){
                    printf("недопустимый размер\n");
                    break;
                }
                rows = r;
                cols = c;
                printf("задан размер матрицы [%zu x %zu]\n", rows, cols);
                break;
            }
            case 'b':{  // заполнить матрицу
                if (rows == 0 || cols == 0){
                    printf("сперва задайте размер матрицы (опция a)\n");
                    break;
                }
                printf("введите %zu значений:\n", rows * cols);
                size_t total = rows * cols;
                size_t k = 0;
                while (k < total){  // пока не заполнили всё
                    if (scanf("%lf", matrix + k) != 1){
                        printf("инвалидный ввод элемента %zu\n", k);
                        break;
                    }
                    k++;
                }
    
                if (k == total) printf("матрица заполнена %zu значениями\n", total);
                else printf("только %zu из %zu значений заполнены\n", k, total);
                break;
            }
            case 'c':{  // показать матрицу
                if (rows == 0 || cols == 0){
                    printf("сперва задайте размер матрицы (опция a)\n");
                    break;
                }
                printf("Матрица [%zux%zu]:\n", rows, cols);
                for (size_t i = 0; i < rows; i++){
                    for (size_t j = 0; j < cols; j++){
                        double *p = matrix + i * cols + j;
                        printf("  [%zu][%zu] значение = %.2f    адреса = %p\n", i, j, *p, (void*)p);
                    }
                }
                break;
            }
            case 'd':{  // функция 10
                if (rows == 0 || cols == 0){
                    printf("сперва задайте размер матрицы (опция a)\n");
                    break;
                }
                col_averages(matrix, rows, cols);
                break;
            }
            case 'e':{  // функция 19
                if (rows == 0 || cols == 0){
                    printf("сперва задайте размер матрицы (опция a)\n");
                    break;
                }
                size_t count = count_positive(matrix, rows, cols);
                printf("положительные элементы: %zu\n", count);
                break;
            }
            case 'f':{  // функция 24
                if (rows == 0 || cols == 0){
                    printf("сперва задайте размер матрицы (опция a)\n");
                    break;
                }
                size_t r, c;
                int rc2 = last_negative_indices(matrix, rows, cols, &r, &c);
                if (rc2 == 0) printf("последний отрицательный элемент в [%zu][%zu]\n(индексация с нуля)\n", r, c);
                else printf("отрицательных элементов нет!\n");
                break;
            }
            case 'g':
                printf("до связи!\n");
                return 0;
            default:
                printf("инвалид: '%c'\n", choice);
                break;
        }
    }
    printf("\nEOF! выход...\n");    // EOF
    return 0;
}