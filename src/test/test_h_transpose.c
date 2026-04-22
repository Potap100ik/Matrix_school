#include "../h_matrix_transpose.h"
#include "test_suite.h"

START_TEST(test_h_trancpose_base_0) {
  enum { ROWS = 3, COLS = 3 };

  double A_m[ROWS][COLS] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
  double E_m[ROWS][COLS] = {{1, 4, 7}, {2, 5, 8}, {3, 6, 9}};

  int result = ck_func_A_result(ROWS, COLS, A_m, E_m, h_transpose);
  ck_assert_int_eq(1, result);
}
END_TEST

START_TEST(test_h_trancpose_err_0) {
  matrix_t A = {0}, result;
  ck_assert_int_eq(ERR_INCORRECT_MATRIX, h_transpose(&A, &result));
}
END_TEST

Suite* suite_h_transpose() {
  Suite* s = suite_create("h_transpose");
  TCase* tc_core = tcase_create("core");

  tcase_add_test(tc_core, test_h_trancpose_base_0);
  tcase_add_test(tc_core, test_h_trancpose_err_0);

  suite_add_tcase(s, tc_core);
  return s;
}
