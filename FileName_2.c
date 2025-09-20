#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>

void multiply_matrices(int n, int** a, int** b, int** c) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            int elem_c = 0;
            for (int r = 0; r < n; r++) {
                elem_c += a[i][r] * b[r][j];
            }
            c[i][j] = elem_c;
        }
    }
}

void fill_matrix(int n, int** matrix) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            matrix[i][j] = rand() % 100 + 1;
        }
    }
}

int** allocate_matrix(int n) {
    int** matrix = (int**)malloc(n * sizeof(int*));
    if (matrix == NULL) return NULL;

    for (int i = 0; i < n; i++) {
        matrix[i] = (int*)malloc(n * sizeof(int));
        if (matrix[i] == NULL) {
            // Освобождаем уже выделенную память в случае ошибки
            for (int j = 0; j < i; j++) {
                free(matrix[j]);
            }
            free(matrix);
            return NULL;
        }
    }
    return matrix;
}

void free_matrix(int n, int** matrix) {
    if (matrix == NULL) return;
    for (int i = 0; i < n; i++) {
        free(matrix[i]);
    }
    free(matrix);
}

int main(void) {
    setlocale(LC_ALL, "Russian");
    setvbuf(stdin, NULL, _IONBF, 0);
    setvbuf(stdout, NULL, _IONBF, 0);

    int sizes[] = { 100, 200, 400, 1000, 2000, 4000, 10000 }; 
    int num_sizes = 7;

    printf("Размер матрицы | Время заполнения (сек) | Время умножения (сек) | Общее время (сек)\n");
    printf("------------------------------------------------------------------------------\n");

    // Инициализация генератора случайных чисел ОДИН РАЗ
    srand(time(NULL));

    for (int s = 0; s < num_sizes; s++) {
        int n = sizes[s];

        // Выделяем память для матриц
        int** a = allocate_matrix(n);
        int** b = allocate_matrix(n);
        int** c = allocate_matrix(n);

        if (a == NULL || b == NULL || c == NULL) {
            printf("Ошибка выделения памяти для размера %d\n", n);
            free_matrix(n, a);
            free_matrix(n, b);
            free_matrix(n, c);
            continue;
        }

        clock_t start_total, end_total;
        clock_t start_fill, end_fill;
        clock_t start_mult, end_mult;
        double time_fill, time_mult, time_total;

        start_total = clock();

        // Заполнение матриц
        start_fill = clock();
        fill_matrix(n, a);
        fill_matrix(n, b);
        end_fill = clock();
        time_fill = (double)(end_fill - start_fill) / CLOCKS_PER_SEC;

        // Умножение матриц
        start_mult = clock();
        multiply_matrices(n, a, b, c);
        end_mult = clock();
        time_mult = (double)(end_mult - start_mult) / CLOCKS_PER_SEC;

        end_total = clock();
        time_total = (double)(end_total - start_total) / CLOCKS_PER_SEC;

        printf("%13d | %21.6f | %21.6f | %15.6f\n", n, time_fill, time_mult, time_total);

        // Освобождаем память
        free_matrix(n, a);
        free_matrix(n, b);
        free_matrix(n, c);
    }

    return 0;
}