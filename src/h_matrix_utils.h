#ifndef h_MATRIX_UTILS_H
#define h_MATRIX_UTILS_H

#include "h_matrix_types.h"
int print_matrix(const matrix_t* A, const char* msg);
void errors__(int func_return, int* err_container);

int no_errors(const int* er);

int create_submatrix(matrix_t* A, matrix_t* result, int row_del, int col_del);
#endif /* h_MATRIX_UTILS_H */
