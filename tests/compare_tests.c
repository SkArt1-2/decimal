#include "tests.h"

// Локальный хелпер, аналогичный тому, что используется в arithmetic_tests.c
static void set_val_local(s21_decimal* d, int number, int scale, int sign) {
  s21_reset(d);
  d->bits[0] = number;
  s21_set_scale(d, scale);
  s21_set_sign(d, sign);
}

START_TEST(test_is_equal_basic) {
  s21_decimal a, b;
  set_val_local(&a, 123, 0, 0);  // 123
  set_val_local(&b, 123, 0, 0);  // 123

  ck_assert_int_eq(s21_is_equal(a, b), 1);
  ck_assert_int_eq(s21_is_not_equal(a, b), 0);
}
END_TEST

START_TEST(test_is_equal_zero_signs) {
  s21_decimal a, b;
  set_val_local(&a, 0, 0, 0);  // +0
  set_val_local(&b, 0, 0, 1);  // -0

  ck_assert_int_eq(s21_is_equal(a, b), 1);
  ck_assert_int_eq(s21_is_not_equal(a, b), 0);
}
END_TEST

START_TEST(test_is_equal_different_scales) {
  s21_decimal a, b;
  // 10.0 == 10.00
  set_val_local(&a, 100, 1, 0);   // 10.0
  set_val_local(&b, 1000, 2, 0);  // 10.00

  ck_assert_int_eq(s21_is_equal(a, b), 1);
}
END_TEST

START_TEST(test_is_not_equal_basic) {
  s21_decimal a, b;
  set_val_local(&a, 123, 0, 0);  // 123
  set_val_local(&b, 124, 0, 0);  // 124

  ck_assert_int_eq(s21_is_equal(a, b), 0);
  ck_assert_int_eq(s21_is_not_equal(a, b), 1);
}
END_TEST

START_TEST(test_is_less_positive) {
  s21_decimal a, b;
  set_val_local(&a, 10, 0, 0);
  set_val_local(&b, 20, 0, 0);

  ck_assert_int_eq(s21_is_less(a, b), 1);
  ck_assert_int_eq(s21_is_less(b, a), 0);
}
END_TEST

START_TEST(test_is_less_negative_positive) {
  s21_decimal a, b;
  set_val_local(&a, 10, 0, 1);  // -10
  set_val_local(&b, 5, 0, 0);   // 5

  ck_assert_int_eq(s21_is_less(a, b), 1);
  ck_assert_int_eq(s21_is_greater(b, a), 1);
}
END_TEST

START_TEST(test_is_less_or_equal_equal) {
  s21_decimal a, b;
  set_val_local(&a, 50, 1, 0);   // 5.0
  set_val_local(&b, 500, 2, 0);  // 5.00

  ck_assert_int_eq(s21_is_less_or_equal(a, b), 1);
  ck_assert_int_eq(s21_is_greater_or_equal(a, b), 1);
}
END_TEST

START_TEST(test_is_less_or_equal_less) {
  s21_decimal a, b;
  set_val_local(&a, 1, 0, 0);
  set_val_local(&b, 2, 0, 0);

  ck_assert_int_eq(s21_is_less_or_equal(a, b), 1);
  ck_assert_int_eq(s21_is_greater_or_equal(a, b), 0);
}
END_TEST

START_TEST(test_is_greater_or_equal_greater) {
  s21_decimal a, b;
  set_val_local(&a, 200, 1, 0);  // 20.0
  set_val_local(&b, 199, 1, 0);  // 19.9

  ck_assert_int_eq(s21_is_greater_or_equal(a, b), 1);
  ck_assert_int_eq(s21_is_less_or_equal(a, b), 0);
}
END_TEST

START_TEST(test_compare_negative_numbers) {
  s21_decimal a, b;
  set_val_local(&a, 10, 0, 1);  // -10
  set_val_local(&b, 20, 0, 1);  // -20

  // -10 > -20
  ck_assert_int_eq(s21_is_less(a, b), 0);
  ck_assert_int_eq(s21_is_greater(a, b), 1);
  ck_assert_int_eq(s21_is_less(b, a), 1);
}
END_TEST

Suite* s21_compare_suite(void) {
  Suite* s;
  TCase* tc_core;

  s = suite_create("s21_compare");
  tc_core = tcase_create("Core");

  tcase_add_test(tc_core, test_is_equal_basic);
  tcase_add_test(tc_core, test_is_equal_zero_signs);
  tcase_add_test(tc_core, test_is_equal_different_scales);
  tcase_add_test(tc_core, test_is_not_equal_basic);
  tcase_add_test(tc_core, test_is_less_positive);
  tcase_add_test(tc_core, test_is_less_negative_positive);
  tcase_add_test(tc_core, test_is_less_or_equal_equal);
  tcase_add_test(tc_core, test_is_less_or_equal_less);
  tcase_add_test(tc_core, test_is_greater_or_equal_greater);
  tcase_add_test(tc_core, test_compare_negative_numbers);

  suite_add_tcase(s, tc_core);
  return s;
}
