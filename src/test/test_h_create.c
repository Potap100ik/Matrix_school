#include <stdlib.h>

#include "../h_matrix_create.h"
#include "test_suite.h"

///////////////////////
// h_remove_matrix //
///////////////////////
/*


INPUT:

=== matrix_t* ===
- A
variants:
- A = PTR
- A = NULL
-- A.matrix  = PTR
-- A.matrix  = NULL
-- A.matrix  - неинициализирован
** A.rows    - no affect
** A.cols    - no affect


OUTPUT:

=== matrix_t* ===
- A - not null
-- A.matrix   = NULL
-- A.rows     = 0
-- A.cols     = 0


RETURN: -


*/

START_TEST(test_h_remove) {
  matrix_t A;
  A.matrix = malloc(1);
  A.columns = 5;
  A.rows = -6;

  matrix_t* result;
  result = &A;

  h_remove_matrix(result);
  ck_assert_int_eq(TEST_OK, ck_empty_matrix(&A));
  ck_assert_ptr_nonnull(result);
}

// указатель A->matrix = NULL

START_TEST(test_h_remove_null_1) {
  matrix_t A;
  A.matrix = NULL;
  A.columns = 5;
  A.rows = -6;

  matrix_t* result;
  result = &A;

  h_remove_matrix(result);
  ck_assert_int_eq(TEST_OK, ck_empty_matrix(&A));
  ck_assert_ptr_nonnull(result);
}

// на входе NULL

START_TEST(test_h_remove_null_2) {
  matrix_t* result = NULL;

  h_remove_matrix(result);
  ck_assert_int_eq(TEST_ERR, ck_empty_matrix(result));
}
END_TEST

///////////////////////
// h_create_matrix //
///////////////////////
/*


INPUT:

=== matrix_t* ===
- A
variants:
- A = NULL

- A = PTR
xx A.matrix  = PTR      - исключено по правилам API
-- A.matrix  = NULL
-- A.matrix  - неинициализирован
** A.rows    - no affect
** A.cols    - no affect

=== int ===
- rows
- columns
-- val    = 0
-- val    < 0
-- val    > 0


OUTPUT:

=== matrix_t* ===
- A           = not null

*** VARIANT 1 *** ERROR
-- A.matrix   = NULL
-- A.rows     = 0
-- A.cols     = 0

*** VARIANT 2 *** OK
-- A.matrix   != NULL
-- A.rows     = rows
-- A.cols     = columns


RETURN:   -1/0/1
 0
  - Предусловия OK:
    -- A != NULL &&
    -- rows > 0 &&
    -- cols > 0

-1
  - ошибка выделения памяти под матрицу

 1
  - передача NULL в параметрах
  - rows, columns - неположительные
*/

// матрица 5х10
START_TEST(test_h_create_base_0) {
  matrix_t A;
  int rows = 5, columns = 10;

  int er = h_create_matrix(rows, columns, &A);
  ck_assert_int_eq(OK_RETURN, er);
  ck_assert_int_eq(rows, A.rows);
  ck_assert_int_eq(columns, A.columns);
  ck_assert_ptr_nonnull(A.matrix);
  h_remove_matrix(&A);
}

// вектор-столбец 5х1
START_TEST(test_h_create_base_1) {
  matrix_t A;
  int rows = 5, columns = 1;

  int er = h_create_matrix(rows, columns, &A);
  ck_assert_int_eq(OK_RETURN, er);
  ck_assert_int_eq(rows, A.rows);
  ck_assert_int_eq(columns, A.columns);
  ck_assert_ptr_nonnull(A.matrix);
  h_remove_matrix(&A);
}

// вектор-строка 1х5
START_TEST(test_h_create_base_2) {
  matrix_t A;
  int rows = 1, columns = 5;

  int er = h_create_matrix(rows, columns, &A);
  ck_assert_int_eq(OK_RETURN, er);
  ck_assert_int_eq(rows, A.rows);
  ck_assert_int_eq(columns, A.columns);
  ck_assert_ptr_nonnull(A.matrix);
  h_remove_matrix(&A);
}

// вектор-элемент 1х1
START_TEST(test_h_create_base_3) {
  matrix_t A;
  int rows = 1, columns = 1;

  int er = h_create_matrix(rows, columns, &A);
  ck_assert_int_eq(OK_RETURN, er);
  ck_assert_int_eq(rows, A.rows);
  ck_assert_int_eq(columns, A.columns);
  ck_assert_ptr_nonnull(A.matrix);
  h_remove_matrix(&A);
}
START_TEST(test_h_create_er_1_0) {
  matrix_t A;
  int rows = -5, columns = 10;

  int er = h_create_matrix(rows, columns, &A);
  ck_assert_int_eq(ERR_INCORRECT_MATRIX, er);
  ck_assert_int_eq(TEST_OK, ck_empty_matrix(&A));
  h_remove_matrix(&A);
}
// некорректные cols = 0
START_TEST(test_h_create_er_1_1) {
  matrix_t A;
  int rows = 5, columns = 0;

  int er = h_create_matrix(rows, columns, &A);
  ck_assert_int_eq(ERR_INCORRECT_MATRIX, er);

  ck_assert_int_eq(TEST_OK, ck_empty_matrix(&A));

  h_remove_matrix(&A);
}

// некорректные result = NULL
START_TEST(test_h_create_er_2) {
  int rows = 5, columns = 8;

  matrix_t* result = NULL;

  int er = h_create_matrix(rows, columns, result);
  ck_assert_int_eq(ERR_INCORRECT_MATRIX, er);
  ck_assert_ptr_null(result);

  h_remove_matrix(result);
}

Suite* suite_h_create() {
  Suite* s = suite_create("h_create");
  TCase* tc_core = tcase_create("core");

  tcase_add_test(tc_core, test_h_remove);
  tcase_add_test(tc_core, test_h_remove_null_1);
  tcase_add_test(tc_core, test_h_remove_null_2);

  tcase_add_test(tc_core, test_h_create_base_0);
  tcase_add_test(tc_core, test_h_create_base_1);
  tcase_add_test(tc_core, test_h_create_base_2);
  tcase_add_test(tc_core, test_h_create_base_3);
  tcase_add_test(tc_core, test_h_create_er_1_0);
  tcase_add_test(tc_core, test_h_create_er_1_1);
  tcase_add_test(tc_core, test_h_create_er_2);

  suite_add_tcase(s, tc_core);
  return s;
}
