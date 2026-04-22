#include "../h_matrix_compare.h"
#include "../h_matrix_create.h"
#include "../h_matrix_determinant.h"
#include "../h_matrix_utils.h"
#include "test_suite.h"

int ck_max_abs(int rows, int cols, double A_m[rows][cols], int k, int* result) {
  int er = TEST_OK;
  matrix_t A;
  init_matrix(&A);
  errors__(copy_matrix(rows, cols, A_m, &A), &er);
  errors__(index_of_max_abs_in_column_downstairs(&A, &k, result), &er);
  h_remove_matrix(&A);
  return er;
}

int ck_det(int rows, int cols, double A_m[rows][cols], double* det) {
  int er = TEST_OK;
  matrix_t A;
  init_matrix(&A);
  errors__(copy_matrix(rows, cols, A_m, &A), &er);
  errors__(h_determinant(&A, det), &er);
  h_remove_matrix(&A);
  return er;
}

START_TEST(test_h_determinant_pattern_swap_0) {
  enum { ROWS = 3, COLS = 3 };
  double A_m[ROWS][COLS] = {
      {7, 8, -9},
      {4, 5, 6},
      {1, 1, 1},

  };
  double expected = 18.0;
  double result;
  ck_assert_int_eq(TEST_OK, ck_det(ROWS, COLS, A_m, &result));
  ck_assert_float_eq_tol(expected, result, h_EPS);
}
END_TEST

START_TEST(test_h_determinant_pattern_swap_1) {
  enum { ROWS = 3, COLS = 3 };
  double A_m[ROWS][COLS] = {
      {4, 5, 6},
      {7, 8, -9},
      {1, 1, 1},
  };
  double expected = -18.0;
  double result;
  ck_assert_int_eq(TEST_OK, ck_det(ROWS, COLS, A_m, &result));
  ck_assert_float_eq_tol(expected, result, h_EPS);
}
END_TEST

START_TEST(test_h_determinant_zero_equal_rows_0) {
  enum { ROWS = 3, COLS = 3 };
  double A_m[ROWS][COLS] = {
      {2, -1, 4},
      {3, 5, 7},
      {3, 5, 7},
  };
  double expected = 0.0;
  double result;

  ck_assert_int_eq(TEST_OK, ck_det(ROWS, COLS, A_m, &result));
  ck_assert_float_eq_tol(expected, result, h_EPS);
}
END_TEST

START_TEST(test_h_determinant_zero_equal_columns_0) {
  enum { ROWS = 3, COLS = 3 };
  double A_m[ROWS][COLS] = {
      {1, 2, 1},
      {4, 5, 4},
      {7, 8, 7},
  };
  double expected = 0.0;
  double result;

  ck_assert_int_eq(TEST_OK, ck_det(ROWS, COLS, A_m, &result));
  ck_assert_float_eq_tol(expected, result, h_EPS);
}
END_TEST

START_TEST(test_h_determinant_zero_column_0) {
  enum { ROWS = 3, COLS = 3 };
  double A_m[ROWS][COLS] = {
      {2, 0, 4},
      {3, 0, 7},
      {5, 0, 9},
  };
  double expected = 0.0;
  double result;

  ck_assert_int_eq(TEST_OK, ck_det(ROWS, COLS, A_m, &result));
  ck_assert_float_eq_tol(expected, result, h_EPS);
}
END_TEST

// index_of_max_abs_in_column_downstairs
START_TEST(test_h_max_val_0) {
  enum { ROWS = 5, COLS = 3 };
  double A_m[ROWS][COLS] = {
      {0, 200, 0}, {0, 5, 0}, {0, 8, 0}, {0, 11, 0}, {0, 14, 0}};
  int expected = 4;
  int result = -1;

  ck_assert_int_eq(TEST_OK, ck_max_abs(ROWS, COLS, A_m, 1, &result));
  ck_assert_int_eq(expected, result);
}
END_TEST

START_TEST(test_h_max_val_1) {
  enum { ROWS = 5, COLS = 3 };
  double A_m[ROWS][COLS] = {
      {0, 0, 0}, {0, 14, 0}, {0, 8, 0}, {0, 11, 0}, {0, 5, 0}};
  int expected = 1;
  int result = -1;

  ck_assert_int_eq(TEST_OK, ck_max_abs(ROWS, COLS, A_m, 1, &result));
  ck_assert_int_eq(expected, result);
}
END_TEST

START_TEST(test_h_max_val_2) {
  enum { ROWS = 5, COLS = 3 };
  double A_m[ROWS][COLS] = {
      {0, 0, 0}, {0, 5, 0}, {0, 14, 0}, {0, 11, 0}, {0, 8, 0}};
  int expected = 2;
  int result = -1;

  ck_assert_int_eq(TEST_OK, ck_max_abs(ROWS, COLS, A_m, 1, &result));
  ck_assert_int_eq(expected, result);
}
END_TEST

START_TEST(test_h_max_val_3) {
  enum { ROWS = 5, COLS = 3 };
  double A_m[ROWS][COLS] = {
      {0, 200, 0}, {0, 5, 0}, {0, 8, 0}, {0, 11, 0}, {0, 0, 0}};
  int expected = 3;
  int result = -1;

  ck_assert_int_eq(TEST_OK, ck_max_abs(ROWS, COLS, A_m, 1, &result));
  ck_assert_int_eq(expected, result);
}
END_TEST

START_TEST(test_h_max_val_4) {
  enum { ROWS = 5, COLS = 3 };
  double A_m[ROWS][COLS] = {
      {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}};
  int expected = 1;
  int result = -1;

  ck_assert_int_eq(TEST_OK, ck_max_abs(ROWS, COLS, A_m, 1, &result));
  ck_assert_int_eq(expected, result);
}
END_TEST

START_TEST(test_h_max_val_5) {
  enum { ROWS = 5, COLS = 3 };
  double A_m[ROWS][COLS] = {
      {0, 0, 0}, {0, -5, 0}, {0, 0, 0}, {0, -11, 0}, {0, -14, 0}};
  int expected = 4;
  int result = -1;

  ck_assert_int_eq(TEST_OK, ck_max_abs(ROWS, COLS, A_m, 1, &result));
  ck_assert_int_eq(expected, result);
}
END_TEST

START_TEST(test_h_max_val_6) {
  enum { ROWS = 5, COLS = 3 };
  double A_m[ROWS][COLS] = {
      {0, -1, 0}, {0, -5, 0}, {0, -8, 0}, {0, -11, 0}, {0, -14, 0}};
  int expected = 4;
  int result = -1;

  ck_assert_int_eq(TEST_OK, ck_max_abs(ROWS, COLS, A_m, 1, &result));
  ck_assert_int_eq(expected, result);
}
END_TEST

Suite* suite_h_determinant() {
  Suite* s = suite_create("h_determinant");
  TCase* tc_core = tcase_create("core");

  tcase_add_test(tc_core, test_h_determinant_pattern_swap_0);
  tcase_add_test(tc_core, test_h_determinant_pattern_swap_1);
  tcase_add_test(tc_core, test_h_determinant_zero_equal_rows_0);
  tcase_add_test(tc_core, test_h_determinant_zero_equal_columns_0);
  tcase_add_test(tc_core, test_h_determinant_zero_column_0);

  tcase_add_test(tc_core, test_h_max_val_0);
  tcase_add_test(tc_core, test_h_max_val_1);
  tcase_add_test(tc_core, test_h_max_val_2);
  tcase_add_test(tc_core, test_h_max_val_3);
  tcase_add_test(tc_core, test_h_max_val_4);
  tcase_add_test(tc_core, test_h_max_val_5);
  tcase_add_test(tc_core, test_h_max_val_6);

  suite_add_tcase(s, tc_core);
  return s;
}
