#include "test_suite.h"

int main() {
  SRunner* sr = srunner_create(NULL);

  srunner_add_suite(sr, suite_h_create());
  srunner_add_suite(sr, suite_h_compare());
  srunner_add_suite(sr, suite_h_arithmetic());
  srunner_add_suite(sr, suite_h_transpose());
  srunner_add_suite(sr, suite_h_cofactor());
  srunner_add_suite(sr, suite_h_determinant());
  srunner_add_suite(sr, suite_h_inverse());
  srunner_add_suite(sr, suite_h_utils());

  srunner_run_all(sr, CK_NORMAL);  // CK_VERBOSE CK_NORMAL
  int failed = srunner_ntests_failed(sr);
  srunner_free(sr);

  return (failed == 0) ? 0 : 1;
}
