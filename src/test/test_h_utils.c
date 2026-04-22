#include "../h_matrix_compare.h"
#include "../h_matrix_create.h"
#include "../h_matrix_utils.h"
#include "test_suite.h"

// проверка результата create_submatrix
int ck_create_submatrix(int rows, int cols, double A_m[rows][cols],
                        double E_m[rows - 1][cols - 1], int row_del,
                        int col_del) {
  int msg = 0, er = 0;

  matrix_t A, result, E;
  errors__(copy_matrix(rows, cols, A_m, &A), &er);
  errors__(copy_matrix(rows - 1, cols - 1, E_m, &E), &er);

  errors__(create_submatrix(&A, &result, row_del, col_del), &er);

  // если нет ошибок вернуть результат сравнения
  msg = !er ? h_eq_matrix(&result, &E) : er;

  h_remove_matrix(&A);
  h_remove_matrix(&E);
  h_remove_matrix(&result);
  return msg;
}

// проверка ошибки при выходе индексов удаляемых элементов за границы матрицы
int ck_create_submatrix_invalid(int rows, int cols, double A_m[rows][cols],
                                int row_del, int col_del) {
  int er = 0;

  matrix_t A, result;
  init_matrix(&A);
  init_matrix(&result);
  errors__(copy_matrix(rows, cols, A_m, &A), &er);
  errors__(create_submatrix(&A, &result, row_del, col_del), &er);

  int msg = TEST_ERR;
  if (er == ERR_CALC_ERROR) {
    msg = ck_empty_matrix(&result);
  }

  h_remove_matrix(&A);
  h_remove_matrix(&result);
  return msg;
}

int ck_create_submatrix_error(int rows, int cols, double A_m[rows][cols],
                              int row_del, int col_del, int expected_error) {
  int er = 0;

  matrix_t A, result;
  init_matrix(&A);
  init_matrix(&result);
  errors__(copy_matrix(rows, cols, A_m, &A), &er);
  errors__(create_submatrix(&A, &result, row_del, col_del), &er);

  int msg = TEST_ERR;
  if (er == expected_error) {
    msg = ck_empty_matrix(&result);
  }

  h_remove_matrix(&A);
  h_remove_matrix(&result);
  return msg;
}

START_TEST(test_create_submatrix_3x3_1_1) {
  enum { ROWS = 3, COLS = 3 };

  double A_m[ROWS][COLS] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
  double E_m[ROWS - 1][COLS - 1] = {{5, 6}, {8, 9}};

  int result = ck_create_submatrix(ROWS, COLS, A_m, E_m, 0, 0);
  ck_assert_int_eq(1, result);
}
END_TEST

START_TEST(test_create_submatrix_3x3_1_2) {
  enum { ROWS = 3, COLS = 3 };

  double A_m[ROWS][COLS] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
  double E_m[ROWS - 1][COLS - 1] = {{4, 6}, {7, 9}};

  int result = ck_create_submatrix(ROWS, COLS, A_m, E_m, 0, 1);
  ck_assert_int_eq(1, result);
}
END_TEST

START_TEST(test_create_submatrix_3x3_1_3) {
  enum { ROWS = 3, COLS = 3 };

  double A_m[ROWS][COLS] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
  double E_m[ROWS - 1][COLS - 1] = {{4, 5}, {7, 8}};

  int result = ck_create_submatrix(ROWS, COLS, A_m, E_m, 0, 2);
  ck_assert_int_eq(1, result);
}
END_TEST

START_TEST(test_create_submatrix_3x3_2_1) {
  enum { ROWS = 3, COLS = 3 };

  double A_m[ROWS][COLS] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
  double E_m[ROWS - 1][COLS - 1] = {{2, 3}, {8, 9}};

  int result = ck_create_submatrix(ROWS, COLS, A_m, E_m, 1, 0);
  ck_assert_int_eq(1, result);
}
END_TEST

START_TEST(test_create_submatrix_3x3_2_2) {
  enum { ROWS = 3, COLS = 3 };

  double A_m[ROWS][COLS] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
  double E_m[ROWS - 1][COLS - 1] = {{1, 3}, {7, 9}};

  int result = ck_create_submatrix(ROWS, COLS, A_m, E_m, 1, 1);
  ck_assert_int_eq(1, result);
}
END_TEST

START_TEST(test_create_submatrix_3x3_2_3) {
  enum { ROWS = 3, COLS = 3 };

  double A_m[ROWS][COLS] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
  double E_m[ROWS - 1][COLS - 1] = {{1, 2}, {7, 8}};

  int result = ck_create_submatrix(ROWS, COLS, A_m, E_m, 1, 2);
  ck_assert_int_eq(1, result);
}
END_TEST

START_TEST(test_create_submatrix_3x3_3_1) {
  enum { ROWS = 3, COLS = 3 };

  double A_m[ROWS][COLS] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
  double E_m[ROWS - 1][COLS - 1] = {{2, 3}, {5, 6}};

  int result = ck_create_submatrix(ROWS, COLS, A_m, E_m, 2, 0);
  ck_assert_int_eq(1, result);
}
END_TEST

START_TEST(test_create_submatrix_3x3_3_2) {
  enum { ROWS = 3, COLS = 3 };

  double A_m[ROWS][COLS] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
  double E_m[ROWS - 1][COLS - 1] = {{1, 3}, {4, 6}};

  int result = ck_create_submatrix(ROWS, COLS, A_m, E_m, 2, 1);
  ck_assert_int_eq(1, result);
}
END_TEST

START_TEST(test_create_submatrix_3x3_3_3) {
  enum { ROWS = 3, COLS = 3 };

  double A_m[ROWS][COLS] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
  double E_m[ROWS - 1][COLS - 1] = {{1, 2}, {4, 5}};

  int result = ck_create_submatrix(ROWS, COLS, A_m, E_m, 2, 2);
  ck_assert_int_eq(1, result);
}
END_TEST

START_TEST(test_create_submatrix_invalid_args) {
  enum { ROWS = 3, COLS = 3 };

  double A_m[ROWS][COLS] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};

  ck_assert_int_eq(TEST_OK,
                   ck_create_submatrix_invalid(ROWS, COLS, A_m, -1, 0));
  ck_assert_int_eq(TEST_OK,
                   ck_create_submatrix_invalid(ROWS, COLS, A_m, 0, -1));
  ck_assert_int_eq(TEST_OK, ck_create_submatrix_invalid(ROWS, COLS, A_m, 3, 0));
  ck_assert_int_eq(TEST_OK, ck_create_submatrix_invalid(ROWS, COLS, A_m, 0, 3));
  ck_assert_int_eq(TEST_OK,
                   ck_create_submatrix_invalid(ROWS, COLS, A_m, -2, 1));
  ck_assert_int_eq(TEST_OK,
                   ck_create_submatrix_invalid(ROWS, COLS, A_m, 1, -2));
}
END_TEST

START_TEST(test_create_submatrix_6x6_4_2) {
  enum { ROWS = 6, COLS = 6 };

  double A_m[ROWS][COLS] = {{1, 2, 3, 4, 5, 6},       {7, 8, 9, 10, 11, 12},
                            {13, 14, 15, 16, 17, 18}, {19, 20, 21, 22, 23, 24},
                            {25, 26, 27, 28, 29, 30}, {31, 32, 33, 34, 35, 36}};
  double E_m[ROWS - 1][COLS - 1] = {{1, 3, 4, 5, 6},
                                    {7, 9, 10, 11, 12},
                                    {13, 15, 16, 17, 18},
                                    {25, 27, 28, 29, 30},
                                    {31, 33, 34, 35, 36}};

  int result = ck_create_submatrix(ROWS, COLS, A_m, E_m, 3, 1);
  ck_assert_int_eq(1, result);
}
END_TEST

START_TEST(test_create_submatrix_1x1_1_1) {
  enum { ROWS = 1, COLS = 1 };

  double A_m[ROWS][COLS] = {{42}};

  ck_assert_int_eq(TEST_OK, ck_create_submatrix_error(ROWS, COLS, A_m, 0, 0,
                                                      ERR_INCORRECT_MATRIX));
}
END_TEST

START_TEST(test_create_submatrix_3x1_2_1) {
  enum { ROWS = 3, COLS = 1 };

  double A_m[ROWS][COLS] = {{5}, {10}, {15}};

  ck_assert_int_eq(TEST_OK, ck_create_submatrix_error(ROWS, COLS, A_m, 1, 0,
                                                      ERR_INCORRECT_MATRIX));
}
END_TEST

START_TEST(test_create_submatrix_1x4_1_3) {
  enum { ROWS = 1, COLS = 4 };

  double A_m[ROWS][COLS] = {{2, 4, 6, 8}};

  ck_assert_int_eq(TEST_OK, ck_create_submatrix_error(ROWS, COLS, A_m, 0, 2,
                                                      ERR_INCORRECT_MATRIX));
}
END_TEST

START_TEST(test_create_submatrix_2x4_2_3) {
  enum { ROWS = 2, COLS = 4 };

  double A_m[ROWS][COLS] = {{1, 2, 3, 4}, {5, 6, 7, 8}};
  double E_m[ROWS - 1][COLS - 1] = {{1, 2, 4}};

  int result = ck_create_submatrix(ROWS, COLS, A_m, E_m, 1, 2);
  ck_assert_int_eq(1, result);
}
END_TEST

START_TEST(test_create_submatrix_3x5_2_4) {
  enum { ROWS = 3, COLS = 5 };

  double A_m[ROWS][COLS] = {
      {1, 2, 3, 4, 5}, {6, 7, 8, 9, 10}, {11, 12, 13, 14, 15}};
  double E_m[ROWS - 1][COLS - 1] = {{1, 2, 3, 5}, {11, 12, 13, 15}};

  int result = ck_create_submatrix(ROWS, COLS, A_m, E_m, 1, 3);
  ck_assert_int_eq(1, result);
}
END_TEST

START_TEST(test_create_submatrix_2x2_2_5) {
  enum { ROWS = 2, COLS = 2 };

  double A_m[ROWS][COLS] = {{1, 2}, {3, 4}};
  double E_m[ROWS - 1][COLS - 1] = {{1}};

  int result = ck_create_submatrix(ROWS, COLS, A_m, E_m, 1, 1);
  ck_assert_int_eq(1, result);
}
END_TEST

Suite* suite_h_utils() {
  Suite* s = suite_create("h_inverse");
  TCase* tc_core = tcase_create("core");

  tcase_add_test(tc_core, test_create_submatrix_3x3_1_1);
  tcase_add_test(tc_core, test_create_submatrix_3x3_1_2);
  tcase_add_test(tc_core, test_create_submatrix_3x3_1_3);
  tcase_add_test(tc_core, test_create_submatrix_3x3_2_1);
  tcase_add_test(tc_core, test_create_submatrix_3x3_2_2);
  tcase_add_test(tc_core, test_create_submatrix_3x3_2_3);
  tcase_add_test(tc_core, test_create_submatrix_3x3_3_1);
  tcase_add_test(tc_core, test_create_submatrix_3x3_3_2);
  tcase_add_test(tc_core, test_create_submatrix_3x3_3_3);
  tcase_add_test(tc_core, test_create_submatrix_invalid_args);
  tcase_add_test(tc_core, test_create_submatrix_6x6_4_2);
  tcase_add_test(tc_core, test_create_submatrix_1x1_1_1);
  tcase_add_test(tc_core, test_create_submatrix_3x1_2_1);
  tcase_add_test(tc_core, test_create_submatrix_1x4_1_3);
  tcase_add_test(tc_core, test_create_submatrix_2x4_2_3);
  tcase_add_test(tc_core, test_create_submatrix_3x5_2_4);
  tcase_add_test(tc_core, test_create_submatrix_2x2_2_5);

  suite_add_tcase(s, tc_core);
  return s;
}
