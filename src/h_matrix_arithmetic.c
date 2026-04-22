#include "h_matrix_arithmetic.h"

#include <math.h>
#include <stddef.h>

#include "h_matrix_compare.h"
#include "h_matrix_create.h"
#include "h_matrix_utils.h"

int h_sum_matrix(matrix_t *A, matrix_t *B, matrix_t *result) {
  if (result == NULL) return ERR_INCORRECT_MATRIX;
  int er = OK_RETURN;
  if (!is_eq_matrix_size(A, B, &er)) {
    errors__(ERR_CALC_ERROR, &er);
    init_matrix(result);
  } else {
    // main part start
    errors__(h_create_matrix(A->rows, A->columns, result), &er);
    for (int i = 0; i < A->rows && !er; ++i) {
      for (int j = 0; j < A->columns && !er; ++j) {
        result->matrix[i][j] = A->matrix[i][j] + B->matrix[i][j];
        errors__(check_double(&(result->matrix[i][j])), &er);
      }
    }
    // main part end
  }
  return er;
}

int h_sub_matrix(matrix_t *A, matrix_t *B, matrix_t *result) {
  if (result == NULL) return ERR_INCORRECT_MATRIX;
  int er = OK_RETURN;
  if (!is_matrix_correct(A) || !is_matrix_correct(B)) {
    er = ERR_INCORRECT_MATRIX;
    init_matrix(result);
  } else {
    // main part start
    matrix_t buffer;
    errors__(h_mult_number(B, -1, &buffer), &er);
    errors__(h_sum_matrix(A, &buffer, result), &er);
    h_remove_matrix(&buffer);
    // main part end
  }
  return er;
}

int h_mult_number(matrix_t *A, double number, matrix_t *result) {
  if (result == NULL) return ERR_INCORRECT_MATRIX;
  int er = OK_RETURN;
  if (!is_matrix_correct(A)) {
    er = ERR_INCORRECT_MATRIX;
    init_matrix(result);
  } else {
    // main part start
    errors__(h_create_matrix(A->rows, A->columns, result), &er);
    for (int i = 0; i < A->rows && !er; ++i) {
      for (int j = 0; j < A->columns && !er; ++j) {
        result->matrix[i][j] = A->matrix[i][j] * number;
        errors__(check_double(&(result->matrix[i][j])), &er);
      }
    }
    // main part end
  }
  return er;
}

int h_mult_matrix(matrix_t *A, matrix_t *B, matrix_t *result) {
  if (result == NULL) return ERR_INCORRECT_MATRIX;

  int er = OK_RETURN;
  if (!is_matrix_size_suitable_for_mult(A, B, &er)) {
    errors__(ERR_CALC_ERROR, &er);
    init_matrix(result);
  } else {
    // main part start
    int rows = A->rows;
    int cols = B->columns;
    int eq = A->columns;  // B->rows = A->columns
    errors__(h_create_matrix(rows, cols, result), &er);
    for (int i = 0; i < A->rows && !er; ++i) {
      for (int j = 0; j < B->columns && !er; ++j) {
        for (int k = 0; k < eq && !er; ++k) {
          result->matrix[i][j] += A->matrix[i][k] * B->matrix[k][j];
        }
        errors__(check_double(&(result->matrix[i][j])), &er);
      }
    }
    // main part end
  }
  return er;
}
