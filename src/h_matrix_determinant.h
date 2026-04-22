#ifndef h_MATRIX_DETERMINANT_H
#define h_MATRIX_DETERMINANT_H

#include "h_matrix_types.h"

int h_determinant(matrix_t *A, double *result);
double fabs_my(double *value);

int index_of_max_abs_in_column_downstairs(matrix_t *A, int *k, int *i_max);
int zero_column(matrix_t *A, int *k, int *sign);

int to_upper_triangular(matrix_t *A, matrix_t *result, int *sign);
#endif /* h_MATRIX_DETERMINANT_H */
