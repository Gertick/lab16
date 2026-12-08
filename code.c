#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <locale.h>

double func(double x)
{
    return fabs(log10(x)) - pow(x - 2.0, 2.0);
}

double* full_elements(double* ptr_array, int size)
{
    double x_start = 2.0, x_end = 4.1;
    double step = (x_end - x_start) / (size - 1);

    for (int i = 0; i < size; i++)
    {
        double x = x_start + i * step;
        ptr_array[i] = func(x);
    }
    return ptr_array;
}

double* calc_elements(double* ptr_array, int size)
{
    double* res = (double*)malloc(size * sizeof(double));
    if (res == NULL)
        return NULL;

    for (int i = 0; i < size; i++)
    {
        if (fabs(ptr_array[i]) == 0.0)
            res[i] = (double)(i + 1);
        else
            res[i] = ptr_array[i];
    }
    return res;
}

int put_elements(double* ptr_array, int size)
{
    for (int i = 0; i < size; i++)
    {
        printf("[%d] = %.4lf\n", i, ptr_array[i]);
    }
    return size;
}


int task1(void)
{
    double* ptr_array;
    int size;

    printf("Введите размер массива: ");
    scanf("%d", &size);

    ptr_array = (double*)malloc(size * sizeof(double));
    if (ptr_array == NULL) {
        puts("error");
        return -1;
    }

    full_elements(ptr_array, size);

    double* new_array = calc_elements(ptr_array, size);
    if (new_array == NULL) {
        free(ptr_array);
        puts("error");
        return -1;
    }

    printf("\nИсходный массив:\n");
    put_elements(ptr_array, size);

    printf("\nПреобразованный массив:\n");
    put_elements(new_array, size);

    free(ptr_array);
    free(new_array);

    return 0;
}


double* full_elements_rand(double* ptr_array, int size)
{
    for (int i = 0; i < size; i++)
    {
        ptr_array[i] = (double)rand() / RAND_MAX * 2.0 - 1.0;
    }
    return ptr_array;
}

int task2()
{
    double* ptr_array;
    int size;

    printf("Введите размер массива: ");
    scanf("%d", &size);

    ptr_array = (double*)malloc(size * sizeof(double));
    if (ptr_array == NULL) {
        puts("error");
        return -1;
    }

    full_elements_rand(ptr_array, size);

    double* new_array = calc_elements(ptr_array, size);

    printf("\nИсходный массив (случайные числа от -1 до 1):\n");
    put_elements(ptr_array, size);

    printf("\nПреобразованный массив:\n");
    put_elements(new_array, size);

    free(ptr_array);
    free(new_array);

    return 0;
}

int delete_k(double* ptr_arr, int size, int k)
{
    int n = size - 1;
    for (int i = k; i < (size - 1); i++)
        ptr_arr[i] = ptr_arr[i + 1];
    return n;
}

int delete_greater_a(double* ptr_arr, int size, double a)
{
    int i = 0;
    while (i < size)
    {
        if (ptr_arr[i] > a)
        {
            size = delete_k(ptr_arr, size, i);
        }
        else
        {
            i++;
        }
    }
    return size;
}

int task2_1()
{
    double* ptr_array;
    int size;

    printf("Введите размер массива: ");
    scanf("%d", &size);

    ptr_array = (double*)malloc(size * sizeof(double));
    if (ptr_array == NULL) {
        puts("error");
        return -1;
    }

    full_elements_rand(ptr_array, size);

    printf("\nИсходный массив:\n");
    put_elements(ptr_array, size);

    double a;
    printf("\nВведите значение A: ");
    scanf("%lf", &a);

    size = delete_greater_a(ptr_array, size, a);

    printf("\nМассив после удаления элементов > %.4lf:\n", a);
    put_elements(ptr_array, size);

    free(ptr_array);

    return 0;
}

double* insert(double* ptr_arr, int* size, int index, double num)
{
    int size_n = (*size) + 1;
    if (ptr_arr == NULL) return NULL;
    double* ptr_arr_n = (double*)realloc(ptr_arr, size_n * sizeof(double));
    if (ptr_arr_n == NULL) return ptr_arr;
    ptr_arr = ptr_arr_n;
    for (int i = size_n - 1; i > index; i--)
        ptr_arr[i] = ptr_arr[i - 1];
    ptr_arr[index] = num;
    *size = size_n;
    return ptr_arr;
}

int task2_2()
{
    double *ptr_array;
    int size;

    printf("Введите размер массива: ");
    scanf("%d", &size);

    ptr_array = (double*)malloc(size * sizeof(double));
    if (ptr_array == NULL) {
        puts("error");
        return -1;
    }

    full_elements_rand(ptr_array, size);

    printf("\nИсходный массив:\n");
    put_elements(ptr_array, size);

    int last_neg = -1;
    for (int i = 0; i < size; i++)
    {
        if (ptr_array[i] < 0.0)
        {
            last_neg = i;
        }
    }

    if (last_neg != -1)
    {
        ptr_array = insert(ptr_array, &size, last_neg + 1, -999.0);
    }

    printf("\nМассив после вставки -999 после последнего отрицательного элемента:\n");
    put_elements(ptr_array, size);

    free(ptr_array);

    return 0;
}

double* build_array_d(const double* a, int n, const double* b, int m, const double* c, int k, int* d_size)
{
    int last_neg = -1;
    for (int i = 0; i < n; i++)
    {
        if (a[i] < 0.0)
            last_neg = i;
    }

    int count_a = (last_neg > 0) ? last_neg : 0;
    int count_b = (m + 1) / 2;
    *d_size = count_a + count_b + k;

    double* d = (double*)malloc((*d_size) * sizeof(double));
    int pos = 0;

    for (int i = last_neg - 1; i >= 0; i--)
    {
        d[pos++] = a[i];
    }

    for (int i = 0; i < m; i += 2)
    {
        d[pos++] = b[i];
    }

    for (int i = 0; i < k; i++)
    {
        d[pos++] = c[i];
    }

    return d;
}

int homework()
{
    int n, m, k;

    printf("Введите размеры массивов a, b, c: ");
    scanf("%d %d %d", &n, &m, &k);

    double* a = (double*)malloc(n * sizeof(double));
    double* b = (double*)malloc(m * sizeof(double));
    double* c = (double*)malloc(k * sizeof(double));
    if (a == NULL || b == NULL || c == NULL) {
        puts("error");
        return -1;
    }

    full_elements_rand(a, n);
    full_elements_rand(b, m);
    full_elements_rand(c, k);

    printf("\nМассив a:\n");
    put_elements(a, n);

    printf("\nМассив b:\n");
    put_elements(b, m);

    printf("\nМассив c:\n");
    put_elements(c, k);

    int d_size = 0;
    double* d = build_array_d(a, n, b, m, c, k, &d_size);

    printf("\nИтоговый массив d:\n");
    put_elements(d, d_size);

    free(a);
    free(b);
    free(c);
    free(d);

    return 0;
}

void main()
{
    setlocale(LC_ALL, "ru_RU.UTF-8");
    task1();

    srand((unsigned int)time(NULL));
    task2();
    task2_1();
    task2_2();
    homework();
}