#ifndef h_MATRIX_H
#define h_MATRIX_H

#include "h_matrix_types.h"

// --- Core API ---
// create
int h_create_matrix(int rows, int columns, matrix_t *result);
void h_remove_matrix(matrix_t *A);

// compare
int h_eq_matrix(matrix_t *A, matrix_t *B);

// arithmetic
int h_sum_matrix(matrix_t *A, matrix_t *B, matrix_t *result);
int h_sub_matrix(matrix_t *A, matrix_t *B, matrix_t *result);
int h_mult_number(matrix_t *A, double number, matrix_t *result);
int h_mult_matrix(matrix_t *A, matrix_t *B, matrix_t *result);

// transpose
int h_transpose(matrix_t *A, matrix_t *result);

// cofactor
int h_calc_complements(matrix_t *A, matrix_t *result);
// determinant
int h_determinant(matrix_t *A, double *result);
// inverse
int h_inverse_matrix(matrix_t *A, matrix_t *result);

#endif /* h_MATRIX_H */
