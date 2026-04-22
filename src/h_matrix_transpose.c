#include "h_matrix_transpose.h"

#include <stddef.h>

#include "h_matrix_compare.h"
#include "h_matrix_create.h"
#include "h_matrix_utils.h"

int h_transpose(matrix_t *A, matrix_t *result) {
  if (result == NULL) return ERR_INCORRECT_MATRIX;
  int er = OK_RETURN;
  if (!is_matrix_correct(A)) {
    er = ERR_INCORRECT_MATRIX;
    init_matrix(result);
  } else {
    // main part start
    errors__(h_create_matrix(A->columns, A->rows, result), &er);
    if (no_errors(&er)) {
      for (int i = 0; i < result->rows; ++i) {
        for (int j = 0; j < result->columns; ++j) {
          result->matrix[i][j] = A->matrix[j][i];
        }
      }
    }
    // main part end
  }
  return er;
}
