#include "tests.h"

static void set_val(s21_decimal* d, int number, int scale, int sign) {
  s21_reset(d);
  d->bits[0] = number;
  s21_set_scale(d, scale);
  s21_set_sign(d, sign);
}

static int is_equal(s21_decimal d1, s21_decimal d2) {
  return d1.bits[0] == d2.bits[0] && d1.bits[1] == d2.bits[1] &&
         d1.bits[2] == d2.bits[2] && d1.bits[3] == d2.bits[3];
}

START_TEST(test_add_1) {
  s21_decimal val1, val2, res, expect;
  set_val(&val1, 10, 0, 0);
  set_val(&val2, 20, 0, 0);
  set_val(&expect, 30, 0, 0);

  int ret = s21_add(val1, val2, &res);
  ck_assert_int_eq(ret, S21_OK);
  ck_assert_int_eq(is_equal(res, expect), 1);
}
END_TEST

START_TEST(test_add_2) {
  s21_decimal val1, val2, res, expect;
  set_val(&val1, 15, 1, 0);
  set_val(&val2, 5, 1, 0);
  set_val(&expect, 20, 1, 0);

  int ret = s21_add(val1, val2, &res);
  ck_assert_int_eq(ret, S21_OK);
  ck_assert_int_eq(is_equal(res, expect), 1);
}
END_TEST

START_TEST(test_sub_1) {
  s21_decimal val1, val2, res, expect;
  set_val(&val1, 20, 0, 0);
  set_val(&val2, 5, 0, 0);
  set_val(&expect, 15, 0, 0);

  int ret = s21_sub(val1, val2, &res);
  ck_assert_int_eq(ret, S21_OK);
  ck_assert_int_eq(is_equal(res, expect), 1);
}
END_TEST

START_TEST(test_sub_2) {
  s21_decimal val1, val2, res, expect;
  set_val(&val1, 5, 0, 0);
  set_val(&val2, 10, 0, 0);
  set_val(&expect, 5, 0, 1);

  int ret = s21_sub(val1, val2, &res);
  ck_assert_int_eq(ret, S21_OK);
  ck_assert_int_eq(is_equal(res, expect), 1);
}
END_TEST

START_TEST(test_mul_1) {
  s21_decimal val1, val2, res, expect;
  set_val(&val1, 12, 1, 0);
  set_val(&val2, 2, 0, 0);
  set_val(&expect, 24, 1, 0);

  int ret = s21_mul(val1, val2, &res);
  ck_assert_int_eq(ret, S21_OK);
  ck_assert_int_eq(is_equal(res, expect), 1);
}
END_TEST

START_TEST(test_mul_overflow) {
  s21_decimal val1, val2, res;
  s21_reset(&val1);
  s21_reset(&val2);
  val1.bits[2] = 0xFFFFFFFF;
  val2.bits[0] = 2;

  int ret = s21_mul(val1, val2, &res);
  ck_assert_int_eq(ret, S21_INF);
}
END_TEST

START_TEST(test_mul_neg_overflow) {
  s21_decimal val1, val2, res;
  s21_reset(&val1);
  s21_reset(&val2);
  val1.bits[2] = 0xFFFFFFFF;
  s21_set_sign(&val1, 1);
  val2.bits[0] = 2;

  int ret = s21_mul(val1, val2, &res);
  ck_assert_int_eq(ret, S21_NEG_INF);
}
END_TEST

START_TEST(test_mul_scale_overflow) {
  s21_decimal val1, val2, res;
  set_val(&val1, 10, 20, 0);
  set_val(&val2, 10, 10, 0);

  int ret = s21_mul(val1, val2, &res);
  ck_assert_int_eq(ret, S21_INF);
}
END_TEST

START_TEST(test_div_1) {
  s21_decimal val1, val2, res, expect;
  set_val(&val1, 10, 0, 0);
  set_val(&val2, 2, 0, 0);
  set_val(&expect, 5, 0, 0);

  int ret = s21_div(val1, val2, &res);
  ck_assert_int_eq(ret, S21_OK);
  ck_assert_int_eq(is_equal(res, expect), 1);
}
END_TEST

START_TEST(test_div_fraction) {
  s21_decimal val1, val2, res;
  set_val(&val1, 5, 0, 0);
  set_val(&val2, 2, 0, 0);

  int ret = s21_div(val1, val2, &res);
  ck_assert_int_eq(ret, S21_OK);
  ck_assert_int_eq(s21_get_scale(&res), 1);
  ck_assert_int_eq(res.bits[0], 25);
}
END_TEST

START_TEST(test_div_by_zero) {
  s21_decimal val1, val2, res;
  set_val(&val1, 10, 0, 0);
  set_val(&val2, 0, 0, 0);

  int ret = s21_div(val1, val2, &res);
  ck_assert_int_eq(ret, S21_NAN);
}
END_TEST

START_TEST(test_div_recurring) {
  s21_decimal val1, val2, res;
  set_val(&val1, 1, 0, 0);
  set_val(&val2, 3, 0, 0);

  int ret = s21_div(val1, val2, &res);
  ck_assert_int_eq(ret, S21_OK);
  ck_assert_int_eq(s21_get_scale(&res), 28);
  ck_assert_int_ne(res.bits[0], 0);
}
END_TEST

START_TEST(test_div_rounding_up) {
  s21_decimal val1, val2, res;
  set_val(&val1, 2, 0, 0);
  set_val(&val2, 3, 0, 0);

  int ret = s21_div(val1, val2, &res);
  ck_assert_int_eq(ret, S21_OK);
  ck_assert_int_eq(s21_get_scale(&res), 28);
  ck_assert_int_eq(res.bits[0] & 1, 1);
}
END_TEST

START_TEST(test_div_signs) {
  s21_decimal val1, val2, res;
  set_val(&val1, 10, 0, 1);
  set_val(&val2, 2, 0, 0);

  int ret = s21_div(val1, val2, &res);
  ck_assert_int_eq(ret, S21_OK);
  ck_assert_int_eq(s21_get_sign(&res), 1);
  ck_assert_int_eq(res.bits[0], 5);
}
END_TEST

START_TEST(test_div_normalization) {
  s21_decimal val1, val2, res;
  set_val(&val1, 24, 1, 0);
  set_val(&val2, 12, 2, 0);

  int ret = s21_div(val1, val2, &res);
  ck_assert_int_eq(ret, S21_OK);
  ck_assert_int_eq(res.bits[0], 20);
  ck_assert_int_eq(s21_get_scale(&res), 0);
}
END_TEST

START_TEST(test_div_small) {
  s21_decimal val1, val2, res;
  set_val(&val1, 2, 0, 0);
  set_val(&val2, 10, 0, 0);

  int ret = s21_div(val1, val2, &res);
  ck_assert_int_eq(ret, S21_OK);
  ck_assert_int_eq(res.bits[0], 2);
  ck_assert_int_eq(s21_get_scale(&res), 1);
}
END_TEST

Suite* s21_arithmetic_suite(void) {
  Suite* s;
  TCase* tc_core;

  s = suite_create("s21_arithmetic");
  tc_core = tcase_create("Core");

  tcase_add_test(tc_core, test_add_1);
  tcase_add_test(tc_core, test_add_2);
  tcase_add_test(tc_core, test_sub_1);
  tcase_add_test(tc_core, test_sub_2);
  tcase_add_test(tc_core, test_mul_1);
  tcase_add_test(tc_core, test_mul_overflow);
  tcase_add_test(tc_core, test_mul_neg_overflow);
  tcase_add_test(tc_core, test_mul_scale_overflow);
  tcase_add_test(tc_core, test_div_1);
  tcase_add_test(tc_core, test_div_fraction);
  tcase_add_test(tc_core, test_div_by_zero);
  tcase_add_test(tc_core, test_div_recurring);
  tcase_add_test(tc_core, test_div_rounding_up);
  tcase_add_test(tc_core, test_div_signs);
  tcase_add_test(tc_core, test_div_normalization);
  tcase_add_test(tc_core, test_div_small);

  suite_add_tcase(s, tc_core);
  return s;
}
