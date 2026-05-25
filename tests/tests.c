
#include "tests.h"

int main() {
  int failed_counter = 0;
  int counter = 0;

  Suite* suites[] = {s21_convert_suite(),    s21_other_suite(),
                     s21_arithmetic_suite(), s21_compare_suite(),
                     s21_lib_utils_suite(),  NULL};

  for (int i = 0; suites[i] != NULL; i++) {
    SRunner* sr = srunner_create(suites[i]);

    srunner_run_all(sr, CK_VERBOSE);
    failed_counter += srunner_ntests_failed(sr);
    counter += srunner_ntests_run(sr);

    srunner_free(sr);
    putchar('\n');
  }

  printf("%d/%d tests failed\n", failed_counter, counter);
  return 0;
}