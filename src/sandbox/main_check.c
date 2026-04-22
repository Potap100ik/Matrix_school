#include <stdio.h>
#include <stdlib.h>

#include "../h_matrix.h"
#include "../h_matrix_create.h"
#include "../h_matrix_determinant.h"
#include "../h_matrix_utils.h"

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

// mult matrix

int main() {
    enum { ROWS = 2, COLS = 4, EQ = 3 };
    double A_[ROWS][EQ] = {
        {7, 8, 9},
        {10, 11, 12},
    };

    double B_[EQ][COLS] = {
        {1, 2, 1, 2},
        {3, 4, 1, 2},
        {5, 6, 1, 2},
    };

    matrix_t A;
    copy_matrix(ROWS, EQ, A_, &A);
    print_matrix(&A, "base matrix");
    matrix_t B;
    copy_matrix(EQ, COLS, B_, &B);
    print_matrix(&B, "base matrix");

    matrix_t result;
    printf("return [%d]\n", h_mult_matrix(&A, &B, &result));
    print_matrix(&result, "result matrix");

    //error
    double det;
    printf("return [%d]\n", h_determinant(&A, &det));
    printf("determ [%lf]\n", det);
    h_remove_matrix(&A);
    h_remove_matrix(&result);
    return 0;
}
