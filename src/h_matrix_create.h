#ifndef h_MATRIX_CREATE_H
#define h_MATRIX_CREATE_H

#include "h_matrix_types.h"

int h_create_matrix(int rows, int columns, matrix_t *result);
void h_remove_matrix(matrix_t *A);

// sup functions
void init_matrix(matrix_t *A);

int copy_data(matrix_t *restrict buffer, matrix_t *restrict target);
#endif /* h_MATRIX_CREATE_H */
