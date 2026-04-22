#include "h_matrix_cofactor.h"

#include <stddef.h>

#include "h_matrix_compare.h"
#include "h_matrix_create.h"
#include "h_matrix_determinant.h"
#include "h_matrix_utils.h"

int h_calc_complements(matrix_t *A, matrix_t *result) {
  if (result == NULL) return ERR_INCORRECT_MATRIX;
  int er = OK_RETURN;
  if (!is_matrix_quatro(A, &er)) {
    errors__(ERR_CALC_ERROR, &er);
    init_matrix(result);

  }
  // main part start
  else if (A->rows == A->columns && A->rows == 1) {
    errors__(h_create_matrix(1, 1, result), &er);
    if (no_errors(&er)) {
      result->matrix[0][0] = 1;
    }
  } else {
    int rows = A->rows;
    int cols = A->columns;
    errors__(h_create_matrix(rows, cols, result), &er);
    for (int i = 0; i < rows && no_errors(&er); ++i) {
      for (int j = 0; j < cols && no_errors(&er); ++j) {
        matrix_t submatrix;
        errors__(create_submatrix(A, &submatrix, i, j), &er);

        double det = 0;
        errors__(h_determinant(&submatrix, &det), &er);
        int sign = (i + j) % 2 == 0 ? 1 : -1;
        result->matrix[i][j] = sign * det;
        h_remove_matrix(&submatrix);
      }
    }
    if (!no_errors(&er)) {
      h_remove_matrix(result);
    }
  }
  // main part end
  return er;
}
