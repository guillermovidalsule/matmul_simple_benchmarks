#include "matmul.h"

void matrix_multiplication(mat_t* m1, mat_t* m2, mat_t* m3, const int N)
{
    transpose_matrix(m2, N);
    for (int ij = 0; ij < N * N; ij++) {
        int i = ij / N;
        int j = ij % N;
        m3[i * N + j] = 0;
        for (int k = 0; k < N; k++) {
            m3[i * N + j] += m1[i * N + k] * m2[j * N + k];
        }
    }
}
