#ifndef h_MATRIX_ARITHMETIC_H
#define h_MATRIX_ARITHMETIC_H

#include "h_matrix_types.h"

int h_sum_matrix(matrix_t *A, matrix_t *B, matrix_t *result);
int h_sub_matrix(matrix_t *A, matrix_t *B, matrix_t *result);
int h_mult_number(matrix_t *A, double number, matrix_t *result);
int h_mult_matrix(matrix_t *A, matrix_t *B, matrix_t *result);

#endif /* h_MATRIX_ARITHMETIC_H */
