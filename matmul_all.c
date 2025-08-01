#include "matmul.h"
#include "matrix_utils.h"

#define BLOCK 32

void matrix_multiplication(mat_t* m1, mat_t* m2, mat_t* m3, const int N) {
  transpose_matrix(m2, N);
  for (int ii = 0; ii < N; ii += BLOCK)
    for (int jj = 0; jj < N; jj += BLOCK)
      for (int kk = 0; kk < N; kk += BLOCK)
        for (int i = ii; i < ii + BLOCK && i < N; i++)
          for (int j = jj; j < jj + BLOCK && j < N; j++) {
            mat_t sum = 0;
            for (int k = kk; k < kk + BLOCK && k < N; k++)
              sum += m1[i * N + k] * m2[j * N + k];
            m3[i * N + j] += sum;
          }
}
