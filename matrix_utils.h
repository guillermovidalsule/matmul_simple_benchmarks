#ifndef MATRIX_UTILS_HH
#define MATRIX_UTILS_HH

#ifndef MAX_VAL
#define MAX_VAL 20
#endif

typedef int mat_t;

/*
 * Populate matrix m1 with random values within the range 0 .. MAX_VAL - 1
 */
void generate_matrix(mat_t* m1, const int N);

/*
 * Print a given matrix
 */
void print_matrix(mat_t* m1, const int N);

/*
 * Transpose a given matrix
 */
void transpose_matrix(mat_t* m1, const int N);

#endif
