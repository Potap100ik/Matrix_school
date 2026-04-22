#include "../h_matrix_arithmetic.h"
#include "../h_matrix_compare.h"
#include "../h_matrix_create.h"
#include "../h_matrix_utils.h"
#include "test_suite.h"

// int h_sum_matrix(matrix_t *A, matrix_t *B, matrix_t *result);

START_TEST(test_h_arithmetic_sum_0) {
  enum { ROWS = 2, COLS = 2 };

  double A_m[ROWS][COLS] = {{1, 2}, {3, 4}};
  double B_m[ROWS][COLS] = {{0, 0}, {0, 0}};
  double E_m[ROWS][COLS] = {{1, 2}, {3, 4}};

  int result = ck_func_AB_result(ROWS, COLS, A_m, B_m, E_m, h_sum_matrix);
  ck_assert_int_eq(1, result);
}
END_TEST

START_TEST(test_h_arithmetic_sum_1) {
  enum { ROWS = 2, COLS = 2 };

  double A_m[ROWS][COLS] = {{1, 2}, {3, 4}};
  double B_m[ROWS][COLS] = {{-1, -2}, {-3, -4}};
  double E_m[ROWS][COLS] = {{0, 0}, {0, 0}};

  int result = ck_func_AB_result(ROWS, COLS, A_m, B_m, E_m, h_sum_matrix);
  ck_assert_int_eq(1, result);
}
END_TEST

// int h_sub_matrix(matrix_t *A, matrix_t *B, matrix_t *result);

START_TEST(test_h_arithmetic_sub_0) {
  enum { ROWS = 2, COLS = 2 };

  double A_m[ROWS][COLS] = {{1, 2}, {3, 4}};
  double B_m[ROWS][COLS] = {{0, 0}, {0, 0}};
  double E_m[ROWS][COLS] = {{1, 2}, {3, 4}};

  int result = ck_func_AB_result(ROWS, COLS, A_m, B_m, E_m, h_sub_matrix);
  ck_assert_int_eq(1, result);
}
END_TEST

START_TEST(test_h_arithmetic_sub_1) {
  enum { ROWS = 2, COLS = 2 };

  double A_m[ROWS][COLS] = {{1, 2}, {3, 4}};
  double B_m[ROWS][COLS] = {{1, 2}, {3, 4}};
  double E_m[ROWS][COLS] = {{0, 0}, {0, 0}};

  int result = ck_func_AB_result(ROWS, COLS, A_m, B_m, E_m, h_sub_matrix);
  ck_assert_int_eq(1, result);
}
END_TEST

START_TEST(test_h_arithmetic_sub_2) {
  enum { ROWS = 2, COLS = 2 };

  double A_m[ROWS][COLS] = {{0, 0}, {0, 0}};
  double B_m[ROWS][COLS] = {{1, 2}, {3, 4}};
  double E_m[ROWS][COLS] = {{-1, -2}, {-3, -4}};

  int result = ck_func_AB_result(ROWS, COLS, A_m, B_m, E_m, h_sub_matrix);
  ck_assert_int_eq(1, result);
}
END_TEST

// int h_mult_number(matrix_t *A, double number, matrix_t *result);

START_TEST(test_h_arithmetic_mul_num_0) {
  enum { ROWS = 2, COLS = 2 };

  double A_m[ROWS][COLS] = {{1, 2}, {3, 4}};
  double num = 0;
  double E_m[ROWS][COLS] = {{0, 0}, {0, 0}};

  int result =
      ck_func_A_result_1_dbl(ROWS, COLS, A_m, num, E_m, h_mult_number);
  ck_assert_int_eq(1, result);
}
END_TEST

START_TEST(test_h_arithmetic_mul_num_1) {
  enum { ROWS = 2, COLS = 2 };

  double A_m[ROWS][COLS] = {{1, 2}, {3, 4}};
  double num = 1;
  double E_m[ROWS][COLS] = {{1, 2}, {3, 4}};

  int result =
      ck_func_A_result_1_dbl(ROWS, COLS, A_m, num, E_m, h_mult_number);
  ck_assert_int_eq(1, result);
}
END_TEST

START_TEST(test_h_arithmetic_mul_num_2) {
  enum { ROWS = 2, COLS = 2 };

  double A_m[ROWS][COLS] = {{1, 2}, {3, 4}};
  double num = -1;
  double E_m[ROWS][COLS] = {{-1, -2}, {-3, -4}};

  int result =
      ck_func_A_result_1_dbl(ROWS, COLS, A_m, num, E_m, h_mult_number);
  ck_assert_int_eq(1, result);
}
END_TEST

// int h_mult_matrix(matrix_t *A, matrix_t *B, matrix_t *result);

START_TEST(test_h_arithmetic_mul_0) {
  enum { ROWS = 3, COLS = 3 };

  double A_m[ROWS][COLS] = {{1, 2, 1}, {4, 2, 2}, {0, 1, 7}};
  double B_m[ROWS][COLS] = {{7, 5, 1}, {2, 1, 2}, {4, 3, 4}};
  double E_m[ROWS][COLS] = {{15, 10, 9}, {40, 28, 16}, {30, 22, 30}};

  int result = ck_func_AB_result(ROWS, COLS, A_m, B_m, E_m, h_mult_matrix);
  ck_assert_int_eq(1, result);
}
END_TEST

// errors

START_TEST(test_h_arithmetic_sum_err_0) {
  matrix_t A = {0}, B = {0}, result;
  ck_assert_int_eq(ERR_INCORRECT_MATRIX, h_sum_matrix(&A, &B, &result));
}
END_TEST

START_TEST(test_h_arithmetic_sum_err_1) {
  enum { ROWS = 3, COLS = 3 };

  double terpila1 = 7;
  double* terpila2 = &terpila1;

  matrix_t A = {.matrix = &terpila2, .rows = ROWS, .columns = COLS},
           B = {.matrix = &terpila2, .rows = ROWS + 1, .columns = COLS}, result;
  ck_assert_int_eq(ERR_CALC_ERROR, h_sum_matrix(&A, &B, &result));
}
END_TEST

START_TEST(test_h_arithmetic_sub_err_0) {
  matrix_t A = {0}, B = {0}, result;
  ck_assert_int_eq(ERR_INCORRECT_MATRIX, h_sub_matrix(&A, &B, &result));
}
END_TEST

START_TEST(test_h_arithmetic_mult_err_0) {
  matrix_t A = {0}, B = {0}, result;
  ck_assert_int_eq(ERR_INCORRECT_MATRIX, h_mult_matrix(&A, &B, &result));
}
END_TEST

START_TEST(test_h_arithmetic_multn_err_0) {
  matrix_t A = {0}, result;
  ck_assert_int_eq(ERR_INCORRECT_MATRIX, h_mult_number(&A, 1, &result));
}
END_TEST

Suite* suite_h_arithmetic() {
  Suite* s = suite_create("h_arithmetic");
  TCase* tc_core = tcase_create("core");

  tcase_add_test(tc_core, test_h_arithmetic_sum_0);
  tcase_add_test(tc_core, test_h_arithmetic_sum_1);
  tcase_add_test(tc_core, test_h_arithmetic_sub_0);
  tcase_add_test(tc_core, test_h_arithmetic_sub_1);
  tcase_add_test(tc_core, test_h_arithmetic_sub_2);
  tcase_add_test(tc_core, test_h_arithmetic_mul_num_0);
  tcase_add_test(tc_core, test_h_arithmetic_mul_num_1);
  tcase_add_test(tc_core, test_h_arithmetic_mul_num_2);

  tcase_add_test(tc_core, test_h_arithmetic_mul_0);

  tcase_add_test(tc_core, test_h_arithmetic_sum_err_0);
  tcase_add_test(tc_core, test_h_arithmetic_sum_err_1);

  tcase_add_test(tc_core, test_h_arithmetic_sub_err_0);
  tcase_add_test(tc_core, test_h_arithmetic_mult_err_0);
  tcase_add_test(tc_core, test_h_arithmetic_multn_err_0);

  suite_add_tcase(s, tc_core);
  return s;
}
