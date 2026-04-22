#include "../h_matrix_cofactor.h"
#include "test_suite.h"

START_TEST(test_h_cofactor_base_0) {
  enum { ROWS = 3, COLS = 3 };

  double A_m[ROWS][COLS] = {{2, 5, 7}, {6, 3, 4}, {5, -2, -3}};
  double E_m[ROWS][COLS] = {{-1, 38, -27}, {1, -41, 29}, {-1, 34, -24}};

  int result = ck_func_A_result(ROWS, COLS, A_m, E_m, h_calc_complements);
  ck_assert_int_eq(1, result);
}
END_TEST

START_TEST(test_h_cofactor_exclude_0) {
  enum { ROWS = 1, COLS = 1 };
  double A_m[ROWS][COLS] = {{5}};
  double E_m[ROWS][COLS] = {{1}};

  int result = ck_func_A_result(ROWS, COLS, A_m, E_m, h_calc_complements);
  ck_assert_int_eq(1, result);
}
END_TEST

START_TEST(test_h_cofactor_err_0) {
  matrix_t A = {0}, result;
  ck_assert_int_eq(ERR_INCORRECT_MATRIX, h_calc_complements(&A, &result));
}
END_TEST

START_TEST(test_h_cofactor_err_1) {
  enum { ROWS = 3, COLS = 3 };

  double terpila1 = 7;
  double* terpila2 = &terpila1;

  matrix_t A = {.matrix = &terpila2, .rows = ROWS, .columns = COLS + 1}, result;
  ck_assert_int_eq(ERR_CALC_ERROR, h_calc_complements(&A, &result));
}
END_TEST

Suite* suite_h_cofactor() {
  Suite* s = suite_create("h_cofactor");
  TCase* tc_core = tcase_create("core");

  tcase_add_test(tc_core, test_h_cofactor_base_0);
  tcase_add_test(tc_core, test_h_cofactor_exclude_0);
  tcase_add_test(tc_core, test_h_cofactor_err_0);
  tcase_add_test(tc_core, test_h_cofactor_err_1);

  suite_add_tcase(s, tc_core);
  return s;
}
