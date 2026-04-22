#include "h_matrix_determinant.h"

#include <stddef.h>

#include "h_matrix_compare.h"
#include "h_matrix_create.h"
#include "h_matrix_utils.h"
int swap_lines(matrix_t *A, const int *line1, const int *line2) {
  if (A == NULL) return ERR_STANDART;
  int er = OK_RETURN;
  if (*line1 < 0 || *line2 < 0 || !(*line1 < A->rows) || !(*line2 < A->rows)) {
    er = ERR_STANDART;
  } else {
    // main part start
    double *buf = A->matrix[*line1];
    A->matrix[*line1] = A->matrix[*line2];
    A->matrix[*line2] = buf;
    // main part end
  }
  return er;
}

double fabs_my(double *value) { return *value < 0 ? -(*value) : *value; }

// поиск индекса для максимального числа лежащего на главной диагонали и ниже
// относительно элемента [k][k]
int index_of_max_abs_in_column_downstairs(matrix_t *A, int *k, int *i_max) {
  if (A == NULL) return ERR_STANDART;
  int er = OK_RETURN;
  if (*k < 0 || !(*k < A->columns) || !(*k < A->rows)) {
    er = ERR_STANDART;
  } else {
    // main part start
    *i_max = *k;
    for (int i = *k; i < A->rows; ++i) {
      if (fabs_my(A->matrix[*i_max] + *k) < fabs_my(A->matrix[i] + *k)) {
        *i_max = i;
      }
    }
    // main part end
  }
  return er;
}

int pivot_choose(matrix_t *A, int *k, int *sign) {
  if (A == NULL) return ERR_STANDART;
  int er = OK_RETURN;
  // main part start
  int i_max = 0;
  errors__(index_of_max_abs_in_column_downstairs(A, k, &i_max), &er);
  if (no_errors(&er)) {
    if (i_max != *k) {
      errors__(swap_lines(A, k, &i_max), &er);
      *sign = -*sign;
    }
  }
  // main part end
  return er;
}

int zero_column(matrix_t *A, int *k, int *sign) {
  if (A == NULL) return ERR_INCORRECT_MATRIX;
  int er = OK_RETURN;
  if (*k < 0 || !(*k < A->columns) || !(*k < A->rows)) {
    er = ERR_STANDART;
  } else {
    // main part start
    errors__(pivot_choose(A, k, sign), &er);
    if (no_errors(&er) && !eq_double(A->matrix[*k][*k], 0.0)) {
      for (int i = *k + 1; i < A->rows; ++i) {
        double mu = A->matrix[i][*k] / A->matrix[*k][*k];
        for (int j = 0; j < A->columns; ++j) {
          A->matrix[i][j] -= mu * A->matrix[*k][j];
        }
      }
    }
    // main part end
  }
  return er;
}

int to_upper_triangular(matrix_t *A, matrix_t *result, int *sign) {
  if (result == NULL) return ERR_INCORRECT_MATRIX;
  int er = OK_RETURN;
  if (!is_matrix_quatro(A, &er)) {
    errors__(ERR_CALC_ERROR, &er);
    init_matrix(result);
  } else {
    // main part start
    int n = A->rows;
    errors__(h_create_matrix(n, n, result), &er);
    errors__(copy_data(A, result), &er);
    if (no_errors(&er)) {
      for (int k = 0; k < n - 1 && no_errors(&er); ++k) {
        errors__(zero_column(result, &k, sign), &er);
      }
    }
    // main part end
  }
  return er;
}

int h_determinant(matrix_t *A, double *result) {
  if (result == NULL) return ERR_INCORRECT_MATRIX;
  int er = OK_RETURN;
  if (!is_matrix_quatro(A, &er)) {
    errors__(ERR_CALC_ERROR, &er);
  } else {
    // main part start
    int n = A->rows;
    matrix_t buffer;
    int sign = 1;
    errors__(to_upper_triangular(A, &buffer, &sign), &er);
    if (no_errors(&er)) {
      *result = 1;
      for (int i = 0; i < n; ++i) {
        *result *= buffer.matrix[i][i];
      }
      *result *= sign;
      h_remove_matrix(&buffer);
    }
    // main part end
  }
  return er;
}
