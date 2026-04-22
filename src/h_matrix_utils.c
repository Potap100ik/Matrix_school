#include "h_matrix_utils.h"

#include <stddef.h>
#include <stdio.h>

#include "h_matrix_create.h"

int print_matrix(const matrix_t* A, const char* msg) {
  if (A == NULL) return ERR_INCORRECT_MATRIX;
  printf("\033[101mmatrix print\033[0m [%s %dx%d] \n", msg == NULL ? "" : msg,
         A->rows, A->columns);
  for (int i = 0; i < A->rows; ++i) {
    for (int j = 0; j < A->columns; ++j) {
      printf("\t%.2f\t", A->matrix[i][j]);
    }
    putchar('\n');
  }
  return 0;
}

void errors__(int func_return, int* err_container) {
  if (err_container != NULL)
    *err_container = *err_container == 0 ? func_return : *err_container;
}

int no_errors(const int* er) { return *er == OK_RETURN ? 1 : 0; }

// вычеркивание из матрицы строки и столбца (для минора)
int create_submatrix(matrix_t* A, matrix_t* result, int row_del_i,
                     int col_del_j) {
  if (A == NULL || result == NULL) return ERR_INCORRECT_MATRIX;
  int er = OK_RETURN;
  if (row_del_i > A->rows - 1 || col_del_j > A->columns - 1 || row_del_i < 0 ||
      col_del_j < 0) {
    er = ERR_CALC_ERROR;
    init_matrix(result);
  } else {
    // main part
    int rows = A->rows - 1;
    int cols = A->columns - 1;
    errors__(h_create_matrix(rows, cols, result), &er);
    if (!no_errors(&er)) {
      init_matrix(result);
    } else {
      for (int i_r = 0, i = 0; i_r < rows; ++i, ++i_r) {
        if (i == row_del_i) ++i;
        for (int j_r = 0, j = 0; j_r < cols; ++j, ++j_r) {
          if (j == col_del_j) ++j;
          result->matrix[i_r][j_r] = A->matrix[i][j];
        }
      }
    }
    // end main part
  }
  return er;
}