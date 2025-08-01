#include "matmul.h"
#include "matrix_utils.h"

#include <stdlib.h>
#include <stdio.h>
#include <time.h>

mat_t m1[MATRIX_SIZE][MATRIX_SIZE];
mat_t m2[MATRIX_SIZE][MATRIX_SIZE];
mat_t m3[MATRIX_SIZE][MATRIX_SIZE];

int main()
{
    generate_matrix(&m1[0][0], MATRIX_SIZE);
    generate_matrix(&m2[0][0], MATRIX_SIZE);
    generate_matrix(&m3[0][0], MATRIX_SIZE);

    if (PRINT) {
        print_matrix(&m1[0][0], MATRIX_SIZE);
        printf("\n");
        print_matrix(&m2[0][0], MATRIX_SIZE);
        printf("\n");
    }

    clock_t start = clock();
    matrix_multiplication(&m1[0][0], &m2[0][0], &m3[0][0], MATRIX_SIZE);
    clock_t end = clock();

    if (PRINT)
        print_matrix(&m3[0][0], MATRIX_SIZE);

    printf("Execution Time(s) %f\n", (double)(end - start) / CLOCKS_PER_SEC);
}
