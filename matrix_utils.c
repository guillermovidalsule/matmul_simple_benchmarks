#include "matrix_utils.h"

#include <time.h>
#include <stdio.h>
#include <stdlib.h>

void generate_matrix(mat_t* m1, const int N)
{
    srand(time(NULL));
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            m1[i * N + j] = (mat_t) (rand() % MAX_VAL);
        }
    }
}

void print_matrix(mat_t* m1, const int N)
{
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N - 1; j++) {
            printf("%d ", m1[i * N + j]);
        }
        printf("%d\n", m1[i * N + N - 1]);
    }
}

void transpose_matrix(mat_t* m1, const int N)
{
    for (int i = 0; i < N-1; i++) {
        for (int j = i+1; j < N; j++) {
            mat_t swap_var = m1[i * N + j];
            m1[i * N + j] = m1[j * N + i];
            m1[j * N + i] = swap_var;
        }
    }
}
