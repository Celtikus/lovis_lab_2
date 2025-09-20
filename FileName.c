#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <locale.h>
#include <windows.h> // Для Windows

// Реализация сортировки Шелла
void shell(int* items, int count)
{
    int i, j, gap, k;
    int x, a[5];
    a[0] = 9; a[1] = 5; a[2] = 3; a[3] = 2; a[4] = 1;

    for (k = 0; k < 5; k++) {
        gap = a[k];
        for (i = gap; i < count; ++i) {
            x = items[i];
            for (j = i - gap; (j >= 0) && (x < items[j]); j = j - gap) {
                items[j + gap] = items[j];
            }
            items[j + gap] = x;
        }
    }
}

// Реализация быстрой сортировки
void qs(int* items, int left, int right)
{
    int i, j;
    int x, y;

    i = left; j = right;
    x = items[(left + right) / 2];

    do {
        while ((items[i] < x) && (i < right)) i++;
        while ((x < items[j]) && (j > left)) j--;

        if (i <= j) {
            y = items[i];
            items[i] = items[j];
            items[j] = y;
            i++; j--;
        }
    } while (i <= j);

    if (left < j) qs(items, left, j);
    if (i < right) qs(items, i, right);
}

// Функция сравнения для qsort
int compare(const void* a, const void* b) {
    return (*(int*)a - *(int*)b);
}

// Функция для создания копии массива
int* copy_array(int* original, int size) {
    int* copy = (int*)malloc(size * sizeof(int));
    memcpy(copy, original, size * sizeof(int));
    return copy;
}

// Высокоточный таймер для Windows
double get_high_resolution_time() {
    static LARGE_INTEGER frequency;
    static BOOL frequency_obtained = FALSE;

    if (!frequency_obtained) {
        QueryPerformanceFrequency(&frequency);
        frequency_obtained = TRUE;
    }

    LARGE_INTEGER counter;
    QueryPerformanceCounter(&counter);

    return (double)counter.QuadPart / frequency.QuadPart;
}

// Функция для измерения времени выполнения с многократным повторением
double measure_sorting_time(void (*sort_func)(int*, int), int* arr, int size, int iterations) {
    int* original = copy_array(arr, size);
    double total_time = 0;

    for (int i = 0; i < iterations; i++) {
        int* temp = copy_array(original, size);
        double start = get_high_resolution_time();
        sort_func(temp, size);
        double end = get_high_resolution_time();
        total_time += (end - start);
        free(temp);
    }

    free(original);
    return total_time / iterations;
}

// Функция для измерения времени выполнения qs
double measure_qs_time(int* arr, int size, int iterations) {
    int* original = copy_array(arr, size);
    double total_time = 0;

    for (int i = 0; i < iterations; i++) {
        int* temp = copy_array(original, size);
        double start = get_high_resolution_time();
        qs(temp, 0, size - 1);
        double end = get_high_resolution_time();
        total_time += (end - start);
        free(temp);
    }

    free(original);
    return total_time / iterations;
}

// Функция для измерения времени выполнения стандартной qsort
double measure_std_qsort_time(int* arr, int size, int iterations) {
    int* original = copy_array(arr, size);
    double total_time = 0;

    for (int i = 0; i < iterations; i++) {
        int* temp = copy_array(original, size);
        double start = get_high_resolution_time();
        qsort(temp, size, sizeof(int), compare);
        double end = get_high_resolution_time();
        total_time += (end - start);
        free(temp);
    }

    free(original);
    return total_time / iterations;
}

// Функции для создания различных типов массивов
int* create_random_array(int size) {
    int* arr = (int*)malloc(size * sizeof(int));
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 10000;
    }
    return arr;
}

int* create_ascending_array(int size) {
    int* arr = (int*)malloc(size * sizeof(int));
    for (int i = 0; i < size; i++) {
        arr[i] = i;
    }
    return arr;
}

int* create_descending_array(int size) {
    int* arr = (int*)malloc(size * sizeof(int));
    for (int i = 0; i < size; i++) {
        arr[i] = size - i - 1;
    }
    return arr;
}

int* create_mixed_array(int size) {
    int* arr = (int*)malloc(size * sizeof(int));
    int half = size / 2;

    // Первая половина - возрастающая
    for (int i = 0; i < half; i++) {
        arr[i] = i;
    }

    // Вторая половина - убывающая
    for (int i = half; i < size; i++) {
        arr[i] = size - i + half - 1;
    }

    return arr;
}

int main() {
    setlocale(LC_ALL, "Russian");
    srand(time(NULL));
    const int SIZE = 10000;
    const int ITERATIONS = 5; // Количество повторений для усреднения

    const char* array_types[] = {
        "Случайный", "Возрастающий", "Убывающий", "Смешанный"
    };

    printf("РЕЗУЛЬТАТЫ ТЕСТИРОВАНИЯ АЛГОРИТМОВ СОРТИРОВКИ (n = %d, %d итераций)\n", SIZE, ITERATIONS);
    printf("==================================================================\n\n");

    printf("%-15s %-18s %-18s %-18s\n",
        "Тип массива", "Shell Sort", "Quick Sort", "Std QSort");
    printf("----------------------------------------------------------------\n");

    for (int type = 0; type < 4; type++) {
        int* arr = NULL;

        // Создаем массив нужного типа
        switch (type) {
        case 0: arr = create_random_array(SIZE); break;
        case 1: arr = create_ascending_array(SIZE); break;
        case 2: arr = create_descending_array(SIZE); break;
        case 3: arr = create_mixed_array(SIZE); break;
        }

        // Измеряем время для каждого алгоритма
        double time_shell = measure_sorting_time(shell, arr, SIZE, ITERATIONS);
        double time_qs = measure_qs_time(arr, SIZE, ITERATIONS);
        double time_std_qsort = measure_std_qsort_time(arr, SIZE, ITERATIONS);

        // Выводим результаты
        printf("%-15s %-18.9f %-18.9f %-18.9f\n",
            array_types[type], time_shell, time_qs, time_std_qsort);

        free(arr);
    }

    printf("\nПримечание: время указано в секундах (9 знаков после запятой)\n");
    printf("Использован высокоточный таймер Windows\n");

    return 0;
}