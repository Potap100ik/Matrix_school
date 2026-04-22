#include "../h_matrix_compare.h"
#include "../h_matrix_create.h"
#include "test_suite.h"

// eq_double

START_TEST(test_h_double_compare_0) {
  double a = 0.0f, b = 0.0f;
  ck_assert_int_eq(1, eq_double(a, b));
}
END_TEST

START_TEST(test_h_double_compare_1) {
  double a = 0.1234567f, b = 0.1234568f;
  ck_assert_int_eq(1, eq_double(a, b));
  ck_assert_int_eq(1, eq_double(-a, -b));
  ck_assert_int_ne(1, eq_double(a, -b));
  ck_assert_int_ne(1, eq_double(-a, b));
}
END_TEST

START_TEST(test_h_double_compare_2) {
  double a = 0.1234570f, b = 0.1234569f;
  ck_assert_int_eq(1, eq_double(a, b));
  ck_assert_int_eq(1, eq_double(-a, -b));
  ck_assert_int_ne(1, eq_double(a, -b));
  ck_assert_int_ne(1, eq_double(-a, b));
}
END_TEST

START_TEST(test_h_double_compare_3) {
  double a = -0.12345681f, b = -0.1234569f;
  ck_assert_int_eq(1, eq_double(a, b));
  ck_assert_int_eq(1, eq_double(-a, -b));
  ck_assert_int_ne(1, eq_double(a, -b));
  ck_assert_int_ne(1, eq_double(-a, b));
}
END_TEST

START_TEST(test_h_double_compare_4) {
  double a = 1234567, b = 1234567;
  ck_assert_int_eq(1, eq_double(a, b));
  ck_assert_int_eq(1, eq_double(-a, -b));
  ck_assert_int_ne(1, eq_double(a, -b));
  ck_assert_int_ne(1, eq_double(-a, b));
}
END_TEST

START_TEST(test_h_double_compare_5) {
  double a = 1234567, b = -1234567;
  ck_assert_int_ne(1, eq_double(a, b));
  ck_assert_int_ne(1, eq_double(-a, -b));
}
END_TEST

START_TEST(test_h_double_compare_6) {
  double a = 0.123457f, b = 0.12345699999999f;
  ck_assert_int_eq(1, eq_double(a, b));
  ck_assert_int_eq(1, eq_double(-a, -b));
  ck_assert_int_ne(1, eq_double(a, -b));
  ck_assert_int_ne(1, eq_double(-a, b));
}
END_TEST

START_TEST(test_h_double_compare_7) {
  double a = 0.12345f, b = 0.12345679f;
  ck_assert_int_ne(1, eq_double(a, b));
  ck_assert_int_ne(1, eq_double(-a, -b));
  ck_assert_int_ne(1, eq_double(a, -b));
  ck_assert_int_ne(1, eq_double(-a, b));
}
END_TEST

///////////////////////
// h_compare_matrix //
///////////////////////

START_TEST(test_h_matrix_eq_0) {
  const int rows = 5, cols = 1;
  double A_m[5][1] = {{0.0}, {0.0}, {0.0}, {0.0}, {0.0}};
  double B_m[5][1] = {{0.0}, {0.0}, {0.0}, {0.0}, {0.0}};
  matrix_t A, B;
  copy_matrix(rows, cols, A_m, &A);
  copy_matrix(rows, cols, B_m, &B);
  ck_assert_int_eq(1, h_eq_matrix(&A, &B));
  h_remove_matrix(&A);
  h_remove_matrix(&B);
}
END_TEST

START_TEST(test_h_matrix_eq_1) {
  const int rows = 1, cols = 5;
  double A_m[1][5] = {{0.0, 0.0, 0.0, 0.0, 0.0}};
  double B_m[1][5] = {{0.0, 0.0, 0.0, 0.0, 0.0}};
  matrix_t A, B;
  copy_matrix(rows, cols, A_m, &A);
  copy_matrix(rows, cols, B_m, &B);
  ck_assert_int_eq(1, h_eq_matrix(&A, &B));
  h_remove_matrix(&A);
  h_remove_matrix(&B);
}
END_TEST

START_TEST(test_h_matrix_eq_2) {
  const int rows = 5, cols = 1;
  double A_m[5][1] = {{0.0}, {0.0}, {0.0}, {0.0}, {0.0}};
  double B_m[5][1] = {{0.0}, {0.0}, {0.0}, {-0.0}, {0.0}};
  matrix_t A, B;
  copy_matrix(rows, cols, A_m, &A);
  copy_matrix(rows, cols, B_m, &B);
  ck_assert_int_eq(1, h_eq_matrix(&A, &B));
  h_remove_matrix(&A);
  h_remove_matrix(&B);
}
END_TEST

START_TEST(test_h_matrix_eq_3) {
  const int rows = 5, cols = 1;
  double A_m[5][1] = {{1234.567890},
                      {1234.567890},
                      {1234.567890},
                      {1234.567890},
                      {1234.567890}};
  double B_m[5][1] = {{1234.567890},
                      {1234.567890},
                      {1234.567890},
                      {1234.567890},
                      {1234.567890}};
  matrix_t A, B;
  copy_matrix(rows, cols, A_m, &A);
  copy_matrix(rows, cols, B_m, &B);
  ck_assert_int_eq(1, h_eq_matrix(&A, &B));
  h_remove_matrix(&A);
  h_remove_matrix(&B);
}
END_TEST

START_TEST(test_h_matrix_eq_4) {
  const int rows = 5, cols = 1;
  double A_m[5][1] = {{-1234.567890},
                      {-1234.567890},
                      {-1234.567890},
                      {-1234.567890},
                      {-1234.567890}};
  double B_m[5][1] = {{-1234.567890},
                      {-1234.567890},
                      {-1234.567890},
                      {-1234.567890},
                      {-1234.567890}};
  matrix_t A, B;
  copy_matrix(rows, cols, A_m, &A);
  copy_matrix(rows, cols, B_m, &B);
  ck_assert_int_eq(1, h_eq_matrix(&A, &B));
  h_remove_matrix(&A);
  h_remove_matrix(&B);
}
END_TEST

START_TEST(test_h_matrix_eq_5) {
  const int rows = 2, cols = 2;
  double A_m[2][2] = {{1, 2}, {3, 4}};
  double B_m[2][2] = {{1, 2}, {3, 4}};
  matrix_t A, B;
  copy_matrix(rows, cols, A_m, &A);
  copy_matrix(rows, cols, B_m, &B);
  ck_assert_int_eq(1, h_eq_matrix(&A, &B));
  h_remove_matrix(&A);
  h_remove_matrix(&B);
}
END_TEST

START_TEST(test_h_matrix_ne_0) {
  const int rows_a = 5, cols_a = 1;
  const int rows_b = 4, cols_b = 1;

  double A_m[5][1] = {{0.0}, {0.0}, {0.0}, {0.0}, {0.0}};
  double B_m[4][1] = {{0.0}, {0.0}, {0.0}, {0.0}};
  matrix_t A, B;
  copy_matrix(rows_a, cols_a, A_m, &A);
  copy_matrix(rows_b, cols_b, B_m, &B);
  ck_assert_int_ne(1, h_eq_matrix(&A, &B));
  h_remove_matrix(&A);
  h_remove_matrix(&B);
}
END_TEST

START_TEST(test_h_matrix_ne_1) {
  const int rows = 5, cols = 1;
  double A_m[5][1] = {{0.0}, {0.0}, {0.0}, {0.0}, {0.0}};
  double B_m[5][1] = {{0.0}, {0.0}, {0.0}, {-0.1}, {0.0}};
  matrix_t A, B;
  copy_matrix(rows, cols, A_m, &A);
  copy_matrix(rows, cols, B_m, &B);
  ck_assert_int_ne(1, h_eq_matrix(&A, &B));
  h_remove_matrix(&A);
  h_remove_matrix(&B);
}
END_TEST

START_TEST(test_h_matrix_ne_2) {
  const int rows = 2, cols = 2;
  double A_m[2][2] = {{1, 2}, {3, 4}};
  double B_m[2][2] = {{1, 0}, {3, 4}};
  matrix_t A, B;
  copy_matrix(rows, cols, A_m, &A);
  copy_matrix(rows, cols, B_m, &B);
  ck_assert_int_ne(1, h_eq_matrix(&A, &B));
  h_remove_matrix(&A);
  h_remove_matrix(&B);
}
END_TEST

Suite* suite_h_compare() {
  Suite* s = suite_create("h_compare");
  TCase* tc_core = tcase_create("core");

  tcase_add_test(tc_core, test_h_double_compare_0);
  tcase_add_test(tc_core, test_h_double_compare_1);
  tcase_add_test(tc_core, test_h_double_compare_2);
  tcase_add_test(tc_core, test_h_double_compare_3);
  tcase_add_test(tc_core, test_h_double_compare_4);
  tcase_add_test(tc_core, test_h_double_compare_5);
  tcase_add_test(tc_core, test_h_double_compare_6);
  tcase_add_test(tc_core, test_h_double_compare_7);

  tcase_add_test(tc_core, test_h_matrix_eq_0);
  tcase_add_test(tc_core, test_h_matrix_eq_1);
  tcase_add_test(tc_core, test_h_matrix_eq_2);
  tcase_add_test(tc_core, test_h_matrix_eq_3);
  tcase_add_test(tc_core, test_h_matrix_eq_4);
  tcase_add_test(tc_core, test_h_matrix_eq_5);
  tcase_add_test(tc_core, test_h_matrix_ne_0);
  tcase_add_test(tc_core, test_h_matrix_ne_1);
  tcase_add_test(tc_core, test_h_matrix_ne_2);

  suite_add_tcase(s, tc_core);
  return s;
}
