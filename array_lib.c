#ifdef _WIN32
#define EXPORT __declspec(dllexport)
#else
#define EXPORT
#endif

/* Библиотека для работы с массивом A(35): поиск экстремумов и их индексов */
#include <stdio.h>
#include <stdlib.h>

#define N 35

EXPORT void run(void)
{
    int a[N], i, min, max;

    /* заполнение случайными числами от -50 до 50 */
    for (i = 0; i < N; i++)
        a[i] = rand() % 101 - 50;

    printf("Массив A(%d):\n", N);
    for (i = 0; i < N; i++)
        printf("%4d%s", a[i], (i + 1) % 10 == 0 ? "\n" : " ");
    printf("\n");

    min = max = a[0];
    for (i = 1; i < N; i++) {
        if (a[i] < min) min = a[i];
        if (a[i] > max) max = a[i];
    }

    printf("Максимум = %d, индексы:", max);
    for (i = 0; i < N; i++)
        if (a[i] == max) printf(" %d", i);

    printf("\nМинимум  = %d, индексы:", min);
    for (i = 0; i < N; i++)
        if (a[i] == min) printf(" %d", i);
    printf("\n");
}
