#include "h_matrix_create.h"

#include <stdlib.h>

#include "h_matrix_compare.h"
#include "h_matrix_utils.h"

int h_create_matrix(int rows, int columns, matrix_t *result) {
  if (result == NULL) return ERR_INCORRECT_MATRIX;
  int er = OK_RETURN;
  if (rows < 1 || columns < 1) {
    er = ERR_INCORRECT_MATRIX;
    init_matrix(result);
  } else {
    result->rows = rows;
    result->columns = columns;
    result->matrix = calloc(sizeof(double *) * result->rows +
                                sizeof(double) * result->rows * result->columns,
                            sizeof(char));
    if (result->matrix == NULL) {
      er = ERR_INCORRECT_MATRIX;
      init_matrix(result);
    } else {
      for (int i = 0; i < result->rows; ++i) {
        result->matrix[i] =
            (double *)(result->matrix + result->rows) + i * result->columns;
      }
    }
  }
  return er;
}

void h_remove_matrix(matrix_t *A) {
  if (A != NULL) {
    if (A->matrix != NULL) {
      free(A->matrix);
    }
    init_matrix(A);
  }
}

void init_matrix(matrix_t *A) {
  if (A != NULL) {
    A->rows = 0;
    A->columns = 0;
    A->matrix = NULL;
  }
}

int copy_data(matrix_t *restrict buffer, matrix_t *restrict target) {
  if (buffer == NULL || target == NULL) return ERR_INCORRECT_MATRIX;
  int er = OK_RETURN;
  if (!is_eq_matrix_size(buffer, target, &er)) {
    errors__(ERR_CALC_ERROR, &er);
  } else {
    target->columns = buffer->columns;
    target->rows = buffer->rows;
    for (int i = 0; i < buffer->rows; ++i) {
      for (int j = 0; j < buffer->columns; ++j) {
        target->matrix[i][j] = buffer->matrix[i][j];
      }
    }
  }
  return er;
}
