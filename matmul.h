#if __riscv_v_intrinsic >= 1000000
#include <riscv_vector.h>
#endif

#include "matrix_utils.h"

#ifndef MATRIX_HH
#define MATRIX_HH

void matrix_multiplication(mat_t* m1, mat_t* m2, mat_t* m3, const int N);

#endif
