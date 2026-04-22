#ifndef TEST_SUITE_H
#define TEST_SUITE_H

#include <check.h>

#include "../h_matrix_types.h"

#define TEST_OK 0
#define TEST_ERR -1
#define TEST_ERR_ROWS -2
#define TEST_ERR_COLS -3
#define TEST_ERR_MATR -4
#define TEST_ERR_MATR_ELEM -5

Suite* suite_h_compare();
Suite* suite_h_create();
Suite* suite_h_arithmetic();
Suite* suite_h_transpose();
Suite* suite_h_cofactor();
Suite* suite_h_determinant();
Suite* suite_h_inverse();
Suite* suite_h_utils();

int copy_matrix(int rows, int cols, const double A[rows][cols], matrix_t* B);

int ck_func_AB_result(int rows, int cols, double A_m[rows][cols],
                      double B_m[rows][cols], double E_m[rows][cols],
                      int (*h_func)(matrix_t*, matrix_t*, matrix_t*));

int ck_func_A_result(int rows, int cols, double A_m[rows][cols],
                     double E_m[rows][cols],
                     int (*h_func)(matrix_t*, matrix_t*));
int ck_func_A_result_1_dbl(int rows, int cols, double A_m[rows][cols],
                           double num, double E_m[rows][cols],
                           int (*h_func)(matrix_t*, double, matrix_t*));

int ck_eq_matrix_field(matrix_t* expected, matrix_t* result);
int ck_empty_matrix(matrix_t* result);
#endif /* TEST_SUITE_H */
