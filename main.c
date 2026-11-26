#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <limits.h>
#include <stdint.h>
#include <ctype.h>
#include "matrixfunc.h"

#define MAX_DIMENSION 1000
#define MAX_ELEMENTS 100000
#define INPUT_SIZE 256

/* Читает строку целиком; слишком длинная строка считается ошибочным вводом. */
static int read_line(char *buffer, size_t size)
{
    size_t length;
    int ch;

    if (fgets(buffer, (int)size, stdin) == NULL) {
        return 0;
    }

    length = 0;
    while (buffer[length] != '\0') {
        ++length;
    }

    if (length > 0 && buffer[length - 1] == '\n') {
        buffer[length - 1] = '\0';
        return 1;
    }

    if (feof(stdin)) {
        return 1;
    }

    ch = getchar();
    if (ch == EOF) {
        return 1;
    }
    while (ch != '\n' && ch != EOF) {
        ch = getchar();
    }
    return -1;
}

static int parse_long_value(const char *line, long *value)
{
    char *end;
    long parsed;

    errno = 0;
    parsed = strtol(line, &end, 10);
    if (line == end || errno == ERANGE) {
        return 0;
    }

    while (isspace((unsigned char)*end)) {
        ++end;
    }
    if (*end != '\0') {
        return 0;
    }

    *value = parsed;
    return 1;
}

static int read_int_value(const char *prompt, int *value)
{
    char line[INPUT_SIZE];
    long parsed;
    int status;

    for (;;) {
        printf("%s", prompt);
        status = read_line(line, sizeof(line));
        if (status == 0) {
            return 0;
        }
        if (status == 1 && parse_long_value(line, &parsed) &&
            parsed >= INT_MIN && parsed <= INT_MAX) {
            *value = (int)parsed;
            return 1;
        }
        printf("Ошибка: введите целое число в диапазоне от %d до %d.\n",
               INT_MIN, INT_MAX);
    }
}

static int read_dimension(const char *prompt, size_t *value)
{
    char line[INPUT_SIZE];
    long parsed;
    int status;

    for (;;) {
        printf("%s", prompt);
        status = read_line(line, sizeof(line));
        if (status == 0) {
            return 0;
        }
        if (status == 1 && parse_long_value(line, &parsed) &&
            parsed >= 1 && parsed <= MAX_DIMENSION) {
            *value = (size_t)parsed;
            return 1;
        }
        printf("Ошибка: размер должен быть целым числом от 1 до %d.\n",
               MAX_DIMENSION);
    }
}

static void print_matrix(const int *matptr, size_t rows, size_t cols)
{
    size_t i;
    size_t j;

    if (matptr == NULL) {
        printf("Матрица не создана.\n");
        return;
    }

    printf("\nМатрица (значение и адрес элемента):\n");
    for (i = 0; i < rows; ++i) {
        for (j = 0; j < cols; ++j) {
            const int *element = matptr + i * cols + j;
            printf("%8d (%p)  ", *element, (const void *)element);
        }
        printf("\n");
    }
}

int main(void)
{
    int *matrix = NULL;
    size_t rows = 0;
    size_t cols = 0;
    int matrix_filled = 0;
    char line[INPUT_SIZE];
    int status;
    int running = 1;

    while (running) {
        printf("\n========== МЕНЮ PW09 (вариант 3) ==========\n");
        printf("a  Задать размер матрицы\n");
        printf("b  Заполнить матрицу\n");
        printf("c  Показать матрицу (значения и адреса)\n");
        printf("d  Среднее арифметическое каждого столбца (функция 10)\n");
        printf("e  Количество положительных элементов (функция 19)\n");
        printf("f  Индексы последнего отрицательного элемента (функция 24)\n");
        printf("g  Выход\n");
        printf("Выберите пункт: ");

        status = read_line(line, sizeof(line));
        if (status == 0) {
            printf("\nПолучен конец входного потока. Завершение программы.\n");
            break;
        }
        if (status != 1) {
            printf("Ошибка: слишком длинный ввод.\n");
            continue;
        }

        /* Разрешаем пробелы вокруг одного символа команды. */
        {
            char *choice = line;
            while (isspace((unsigned char)*choice)) {
                ++choice;
            }
            if (choice[0] == '\0' || choice[1] != '\0') {
                printf("Ошибка: выберите одну команду от a до g.\n");
                continue;
            }

            switch (*choice) {
                case 'a': {
                    size_t new_rows;
                    size_t new_cols;
                    int *new_matrix;

                    if (!read_dimension("Количество строк: ", &new_rows) ||
                        !read_dimension("Количество столбцов: ", &new_cols)) {
                        printf("\nПолучен конец входного потока. Завершение программы.\n");
                        running = 0;
                        break;
                    }

                    if (new_rows > MAX_ELEMENTS / new_cols) {
                        printf("Ошибка: матрица слишком большая (максимум %d элементов).\n",
                               MAX_ELEMENTS);
                        break;
                    }

                    new_matrix = malloc(new_rows * new_cols * sizeof(*new_matrix));
                    if (new_matrix == NULL) {
                        printf("Ошибка: не удалось выделить память.\n");
                        break;
                    }

                    free(matrix);
                    matrix = new_matrix;
                    rows = new_rows;
                    cols = new_cols;
                    matrix_filled = 0;
                    printf("Размер матрицы задан: %zu x %zu.\n", rows, cols);
                    break;
                }

                case 'b': {
                    size_t i;
                    size_t j;
                    int input_ok = 1;

                    if (matrix == NULL) {
                        printf("Сначала задайте размер матрицы (пункт a).\n");
                        break;
                    }

                    printf("Введите элементы матрицы построчно.\n");
                    for (i = 0; i < rows && input_ok; ++i) {
                        for (j = 0; j < cols; ++j) {
                            char prompt[80];
                            (void)snprintf(prompt, sizeof(prompt),
                                           "Элемент [%zu][%zu]: ", i, j);
                            if (!read_int_value(prompt,
                                                matrix + i * cols + j)) {
                                input_ok = 0;
                                break;
                            }
                        }
                    }

                    if (!input_ok) {
                        printf("\nПолучен конец входного потока. Завершение программы.\n");
                        running = 0;
                    } else {
                        matrix_filled = 1;
                        printf("Матрица успешно заполнена.\n");
                    }
                    break;
                }

                case 'c':
                    if (!matrix_filled) {
                        printf("Матрица ещё не заполнена. Используйте пункт b.\n");
                    } else {
                        print_matrix(matrix, rows, cols);
                    }
                    break;

                case 'd':
                    if (!matrix_filled) {
                        printf("Сначала задайте размер и заполните матрицу.\n");
                    } else {
                        column_averages(matrix, rows, cols);
                    }
                    break;

                case 'e':
                    if (!matrix_filled) {
                        printf("Сначала задайте размер и заполните матрицу.\n");
                    } else {
                        printf("Количество положительных элементов: %zu\n",
                               count_positive(matrix, rows, cols));
                    }
                    break;

                case 'f':
                    if (!matrix_filled) {
                        printf("Сначала задайте размер и заполните матрицу.\n");
                    } else {
                        size_t found_row = 0;
                        size_t found_col = 0;
                        if (find_last_negative(matrix, rows, cols,
                                               &found_row, &found_col) == 0) {
                            printf("Последний отрицательный элемент: %d\n",
                                   *(matrix + found_row * cols + found_col));
                            printf("Индексы (с нуля): строка %zu, столбец %zu.\n",
                                   found_row, found_col);
                        } else {
                            printf("В матрице нет отрицательных элементов.\n");
                        }
                    }
                    break;

                case 'g':
                    running = 0;
                    break;

                default:
                    printf("Ошибка: неизвестная команда. Выберите пункт от a до g.\n");
                    break;
            }
        }
    }

    free(matrix);
    printf("Программа завершена.\n");
    return 0;
}
