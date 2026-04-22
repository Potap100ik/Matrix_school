#ifndef h_MATRIX_TYPES_H
#define h_MATRIX_TYPES_H

// ERRORS
// -1 — внутренняя обработка ошибок
//  0 — OK;
//  1 — Ошибка, некорректная матрица;
//  2 — Ошибка вычисления (несовпадающие размеры матриц; матрица, для которой
//  нельзя провести вычисления и т. д.).

#define ERR_STANDART -1

#define OK_RETURN 0

#define ERR_INCORRECT_MATRIX 1
#define ERR_CALC_ERROR 2
#define ERR_ZERO_PIVOT 3

#define h_EPS 1e-6

typedef struct matrix_struct {
  double **matrix;
  int rows;
  int columns;
} matrix_t;

#endif /* h_MATRIX_TYPES_H */
