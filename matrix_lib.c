#ifdef _WIN32
#define EXPORT __declspec(dllexport)
#else
#define EXPORT
#endif

/* Библиотека для работы с матрицей B(8x5): поиск экстремумов и их индексов */
#include <stdio.h>
#include <stdlib.h>

#define ROWS 8
#define COLS 5

EXPORT void run(void)
{
    int b[ROWS][COLS], i, j, min, max;

    for (i = 0; i < ROWS; i++)
        for (j = 0; j < COLS; j++)
            b[i][j] = rand() % 101 - 50;

    printf("Матрица B(%dx%d):\n", ROWS, COLS);
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++)
            printf("%4d ", b[i][j]);
        printf("\n");
    }

    min = max = b[0][0];
    for (i = 0; i < ROWS; i++)
        for (j = 0; j < COLS; j++) {
            if (b[i][j] < min) min = b[i][j];
            if (b[i][j] > max) max = b[i][j];
        }

    printf("Максимум = %d, индексы [i][j]:", max);
    for (i = 0; i < ROWS; i++)
        for (j = 0; j < COLS; j++)
            if (b[i][j] == max) printf(" [%d][%d]", i, j);

    printf("\nМинимум  = %d, индексы [i][j]:", min);
    for (i = 0; i < ROWS; i++)
        for (j = 0; j < COLS; j++)
            if (b[i][j] == min) printf(" [%d][%d]", i, j);
    printf("\n");
}
