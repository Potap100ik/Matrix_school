#ifndef h_MATRIX_COMPARE_H
#define h_MATRIX_COMPARE_H

#include "h_matrix_types.h"

int h_eq_matrix(matrix_t* A, matrix_t* B);
int eq_double(double a, double b);
int is_matrix_correct(const matrix_t* A);
int is_eq_matrix_size(const matrix_t* A, const matrix_t* B, int* er);
int is_matrix_size_suitable_for_mult(const matrix_t* A, const matrix_t* B,
                                     int* er);

int check_double(const double* d);

int is_matrix_quatro(const matrix_t* A, int* er);
#endif /* h_MATRIX_COMPARE_H */
