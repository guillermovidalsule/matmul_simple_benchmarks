#include "matmul.h"

void matrix_multiplication(mat_t* m1, mat_t* m2, mat_t* m3, const int N)
{
    for (int ij = 0; ij < N * N; ij++) {
        int i = ij / N;
        int j = ij % N;
        m3[ij] = 0;
        for (int k = 0; k < N; k++) {
            m3[ij] += m1[i * N + k] * m2[k * N + j];
        }
    }
}
