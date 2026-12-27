// Лабораторная работа 16, вариант 22. Сайкин М.С., БТИИ-261
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#ifdef _WIN32
#include <windows.h>
#endif

// Выделяет память под n чисел, при ошибке завершает программу
double* create(int n) {
    double* p = (double*)malloc(n * sizeof(double));
    if (p == NULL) {
        puts("error");
        exit(1);
    }
    return p;
}

int readSize(const char* prompt) {
    char line[64];
    int n;
    for (;;) {
        printf("%s (1..100): ", prompt);
        if (!fgets(line, sizeof(line), stdin)) exit(1);
        if (sscanf(line, "%d", &n) == 1 && n >= 1 && n <= 100) return n;
        puts("Неверный ввод, повторите.");
    }
}

// Заполнение значениями функции y = sin(i)
double* full_elements(double* ptr_array, int size) {
    for (int i = 0; i < size; i++)
        ptr_array[i] = sin((double)i);
    return ptr_array;
}

// Преобразование: новый массив из квадратов элементов
double* calc_elements(double* ptr_array, int size) {
    double* result = create(size);
    for (int i = 0; i < size; i++)
        result[i] = ptr_array[i] * ptr_array[i];
    return result;
}

int put_elements(double* ptr_array, int size) {
    for (int i = 0; i < size; i++)
        printf("%9.3f%s", ptr_array[i], (i + 1) % 8 == 0 ? "\n" : "");
    printf("\n");
    return size;
}

// Случайные числа от -1 до 1
void fill_random(double* ptr_array, int size) {
    for (int i = 0; i < size; i++)
        ptr_array[i] = 2.0 * rand() / RAND_MAX - 1.0;
}

// Удаление элемента с индексом k, возвращает новое число элементов
int delete_k(double* ptr_arr, int size, int k) {
    for (int i = k; i < size - 1; i++)
        ptr_arr[i] = ptr_arr[i + 1];
    return size - 1;
}

// Вариант 6: удаление всех отрицательных
int delete_negative(double* ptr_arr, int size) {
    for (int i = size - 1; i >= 0; i--)
        if (ptr_arr[i] < 0)
            size = delete_k(ptr_arr, size, i);
    return size;
}

// Вставка num в позицию index
double* insert(double* ptr_arr, int* size, int index, double num) {
    double* p = (double*)realloc(ptr_arr, (*size + 1) * sizeof(double));
    if (p == NULL) {
        puts("error");
        free(ptr_arr);
        exit(1);
    }
    for (int i = *size; i > index; i--)
        p[i] = p[i - 1];
    p[index] = num;
    (*size)++;
    return p;
}

// Вариант 6: вставка -999 после каждого положительного
double* insert_after_positive(double* ptr_arr, int* size) {
    for (int i = *size - 1; i >= 0; i--)
        if (ptr_arr[i] > 0)
            ptr_arr = insert(ptr_arr, size, i + 1, -999);
    return ptr_arr;
}

// ДЗ 22: элементы a, b, c до последнего отрицательного, в обратном порядке
double* make_d(const double* a, int n, const double* b, int m,
    const double* c, int l, int* h) {
    int total = n + m + l, k = 0, last = -1;
    double* all = create(total);
    for (int i = 0; i < n; i++) all[k++] = a[i];
    for (int i = 0; i < m; i++) all[k++] = b[i];
    for (int i = 0; i < l; i++) all[k++] = c[i];

    for (int i = 0; i < total; i++)
        if (all[i] < 0) last = i;

    *h = last > 0 ? last : 0;
    double* d = create(*h > 0 ? *h : 1);
    for (int i = 0; i < *h; i++)
        d[i] = all[*h - 1 - i];
    free(all);
    return d;
}

void task1(void) {
    puts("\n--- Задание 1 ---");
    int size = readSize("Размер массива");
    double* ptr_array = full_elements(create(size), size);
    double* result = calc_elements(ptr_array, size);
    puts("Исходный массив:");
    put_elements(ptr_array, size);
    puts("Квадраты элементов:");
    put_elements(result, size);
    free(ptr_array);
    free(result);
}

void task2(void) {
    puts("\n--- Задание 2 ---");
    int size = readSize("Размер массива");
    double* a = create(size);
    double* b = create(size);
    fill_random(a, size);
    for (int i = 0; i < size; i++) b[i] = a[i];   // копия для п. 2.2
    puts("Исходный массив:");
    put_elements(a, size);

    int n = delete_negative(a, size);
    puts("После удаления отрицательных:");
    put_elements(a, n);

    int m = size;
    b = insert_after_positive(b, &m);
    puts("Вставка -999 после каждого положительного:");
    put_elements(b, m);
    free(a);
    free(b);
}

void homework(void) {
    puts("\n--- ДЗ, вариант 22 ---");
    int n = readSize("Размер массива a");
    int m = readSize("Размер массива b");
    int l = readSize("Размер массива c");
    double* a = create(n);
    double* b = create(m);
    double* c = create(l);
    fill_random(a, n);
    fill_random(b, m);
    fill_random(c, l);
    puts("a:"); put_elements(a, n);
    puts("b:"); put_elements(b, m);
    puts("c:"); put_elements(c, l);

    int h;
    double* d = make_d(a, n, b, m, c, l, &h);
    printf("d (элементов: %d):\n", h);
    put_elements(d, h);
    free(a);
    free(b);
    free(c);
    free(d);
}

int main(void) {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    srand((unsigned)time(NULL));
    task1();
    task2();
    homework();
    return 0;
}