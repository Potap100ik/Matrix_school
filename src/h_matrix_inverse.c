#include "h_matrix_inverse.h"

#include <stddef.h>

#include "h_matrix_arithmetic.h"
#include "h_matrix_cofactor.h"
#include "h_matrix_compare.h"
#include "h_matrix_create.h"
#include "h_matrix_determinant.h"
#include "h_matrix_transpose.h"
#include "h_matrix_utils.h"

int h_inverse_matrix(matrix_t *A, matrix_t *result) {
  if (result == NULL) return ERR_INCORRECT_MATRIX;
  int er = OK_RETURN;
  double det;
  errors__(h_determinant(A, &det), &er);
  if (!no_errors(&er)) {
    init_matrix(result);
  } else {
    {
      if (fabs_my(&det) < 1e-12) {
        er = ERR_CALC_ERROR;
        init_matrix(result);
      } else {
        // main part start
        double k = 1.0 / det;
        matrix_t compl, transpose;
        errors__(h_calc_complements(A, &compl ), &er);
        errors__(h_transpose(&compl, &transpose), &er);
        errors__(h_mult_number(&transpose, k, result), &er);
        h_remove_matrix(&compl );
        h_remove_matrix(&transpose);
        // main part end
      }
    }
  }
  return er;
}
