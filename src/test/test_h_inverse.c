#include "../h_matrix_inverse.h"
#include "test_suite.h"

START_TEST(test_h_inverse_base_0) {
  enum { ROWS = 3, COLS = 3 };

  double A_m[ROWS][COLS] = {{2, 5, 7}, {6, 3, 4}, {5, -2, -3}};
  double E_m[ROWS][COLS] = {{1, -1, 1}, {-38, 41, -34}, {27, -29, 24}};

  int result = ck_func_A_result(ROWS, COLS, A_m, E_m, h_inverse_matrix);
  ck_assert_int_eq(1, result);
}
END_TEST

START_TEST(test_h_inverse_base_zerodet_0) {
  enum { ROWS = 3, COLS = 3 };
  double A_m[ROWS][COLS] = {
      {7, 8, -9},
      {4, 4, 4},
      {1, 1, 1},
  };
  double E_m[ROWS][COLS] = {0};
  int result = ck_func_A_result(ROWS, COLS, A_m, E_m, h_inverse_matrix);
  ck_assert_int_eq(ERR_CALC_ERROR, result);
}
END_TEST

START_TEST(test_h_inverse_1x1_small_nonzero) {
  enum { ROWS = 1, COLS = 1 };

  double A_m[ROWS][COLS] = {{5e-8}};
  double E_m[ROWS][COLS] = {{20000000.0}};

  int result = ck_func_A_result(ROWS, COLS, A_m, E_m, h_inverse_matrix);
  ck_assert_int_eq(1, result);
}
END_TEST

Suite* suite_h_inverse() {
  Suite* s = suite_create("h_inverse");
  TCase* tc_core = tcase_create("core");

  tcase_add_test(tc_core, test_h_inverse_base_0);
  tcase_add_test(tc_core, test_h_inverse_base_zerodet_0);
  tcase_add_test(tc_core, test_h_inverse_1x1_small_nonzero);

  suite_add_tcase(s, tc_core);
  return s;
}
