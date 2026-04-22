#include "test_suite.h"

#include "../h_matrix_compare.h"
#include "../h_matrix_create.h"
#include "../h_matrix_utils.h"

// копирование статической матрицы в динамическую типа matrix_t
int copy_matrix(int rows, int cols, const double A[rows][cols], matrix_t* B) {
  int er = h_create_matrix(rows, cols, B);
  if (er == 0) {
    for (int i = 0; i < rows; ++i) {
      for (int j = 0; j < cols; ++j) {
        B->matrix[i][j] = A[i][j];
      }
    }
  }
  return er;
}

// проверка результата выполнения функции рассчитанной на 1 ВХОДНУЮ матрицу
// выходную (A, B, result)
int ck_func_A_result(int rows, int cols, double A_m[rows][cols],
                     double E_m[rows][cols],
                     int (*h_func)(matrix_t*, matrix_t*)) {
  int msg = 0, er = 0;

  matrix_t A, result, E;
  errors__(copy_matrix(rows, cols, A_m, &A), &er);
  errors__(copy_matrix(rows, cols, E_m, &E), &er);
  // init_matrix(&result);

  errors__(h_func(&A, &result), &er);

  msg = !er ? h_eq_matrix(&result, &E) : er;

  h_remove_matrix(&A);
  h_remove_matrix(&E);
  h_remove_matrix(&result);
  return msg;
}
// проверка результата выполнения функции рассчитанной на 2 входные матрицы и 1
// выходную (A, B, result)
int ck_func_AB_result(int rows, int cols, double A_m[rows][cols],
                      double B_m[rows][cols], double E_m[rows][cols],
                      int (*h_func)(matrix_t*, matrix_t*, matrix_t*)) {
  int msg = 0, er = 0;

  matrix_t A, B, result, E;
  errors__(copy_matrix(rows, cols, A_m, &A), &er);
  errors__(copy_matrix(rows, cols, B_m, &B), &er);
  errors__(copy_matrix(rows, cols, E_m, &E), &er);
  // init_matrix(&result);

  errors__(h_func(&A, &B, &result), &er);

  msg = !er ? h_eq_matrix(&result, &E) : er;

  h_remove_matrix(&A);
  h_remove_matrix(&B);
  h_remove_matrix(&E);
  h_remove_matrix(&result);
  return msg;
}

// проверка результата выполнения функции рассчитанной на 1 входную матрицу и 1
// выходную (A, result) + 1 double
int ck_func_A_result_1_dbl(int rows, int cols, double A_m[rows][cols],
                           double num, double E_m[rows][cols],
                           int (*h_func)(matrix_t*, double, matrix_t*)) {
  int msg = 0, er = 0;

  matrix_t A, result, E;
  errors__(copy_matrix(rows, cols, A_m, &A), &er);
  errors__(copy_matrix(rows, cols, E_m, &E), &er);
  // init_matrix(&result);

  errors__(h_func(&A, num, &result), &er);

  msg = !er ? h_eq_matrix(&result, &E) : er;

  h_remove_matrix(&A);
  h_remove_matrix(&E);
  h_remove_matrix(&result);
  return msg;
}

int ck_empty_matrix(matrix_t* result) {
  if (result == NULL) return TEST_ERR;
  int flag = TEST_OK;
  if (result->rows != 0)
    flag = TEST_ERR_ROWS;
  else if (result->columns != 0)
    flag = TEST_ERR_COLS;
  else if (result->matrix != NULL)
    flag = TEST_ERR_MATR;
  return flag;
}

int ck_eq_matrix_field(matrix_t* expected, matrix_t* result) {
  // если указатели на одну память - ошибка в составлении теста
  if (expected == NULL || result == NULL || expected == result) return TEST_ERR;

  int flag = TEST_OK;
  if (expected->rows != result->rows)
    flag = TEST_ERR;
  else if (expected->columns != result->columns)
    flag = TEST_ERR;
  else {
    if (expected->matrix == NULL || result->matrix == NULL)
      flag = TEST_ERR_MATR;
    else {
      int rows = expected->rows;
      int cols = expected->columns;
      for (int i = 0; i < rows && flag == TEST_OK; ++i) {
        for (int j = 0; j < cols && flag == TEST_OK; ++j) {
          if (expected->matrix[i][j] != result->matrix[i][j])
            flag = TEST_ERR_MATR_ELEM;
        }
      }
    }
  }
  return flag;
}