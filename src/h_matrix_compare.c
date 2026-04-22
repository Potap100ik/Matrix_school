#include "h_matrix_compare.h"

#include <math.h>
#include <stddef.h>

int h_eq_matrix(matrix_t* A, matrix_t* B) {
  int result = 0;
  int er = OK_RETURN;
  if (is_eq_matrix_size(A, B, &er)) {
    // main part start
    result = 1;
    for (int i = 0; i < A->rows && result == 1; ++i) {
      for (int j = 0; j < A->columns && result == 1; ++j) {
        result = eq_double(A->matrix[i][j], B->matrix[i][j]);
      }
    }
    // main part end
  }
  return result;
}

int eq_double(double a, double b) {
  double div_ = a - b;
  if (div_ < 0) div_ = -div_;

  return div_ < h_EPS;
}

int is_matrix_correct(const matrix_t* A) {
  return A != NULL && A->matrix != NULL && A->rows > 0 && A->columns > 0;
}

int is_eq_matrix_size(const matrix_t* A, const matrix_t* B, int* er) {
  int result = 0;
  if (!is_matrix_correct(A) || !is_matrix_correct(B))
    *er = ERR_INCORRECT_MATRIX;

  else
    result = A->columns == B->columns && A->rows == B->rows;

  return result;
}

int is_matrix_size_suitable_for_mult(const matrix_t* A, const matrix_t* B,
                                     int* er) {
  int result = 0;
  if (!is_matrix_correct(A) || !is_matrix_correct(B))
    *er = ERR_INCORRECT_MATRIX;

  else
    result = A->columns == B->rows;
  return result;
}

int check_double(const double* d) {
  return (isnan(*d) || isinf(*d)) ? ERR_CALC_ERROR : 0;
}

// проверка квадратности матрицы
int is_matrix_quatro(const matrix_t* A, int* er) {
  int result = 0;
  if (!is_matrix_correct(A))
    *er = ERR_INCORRECT_MATRIX;
  else
    result = A->rows == A->columns;
  return result;
}
