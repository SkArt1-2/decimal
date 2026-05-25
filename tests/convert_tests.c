
#include "tests.h"

#pragma region from_int_to_decimal

START_TEST(from_int_to_decimal_positive) {
  s21_decimal result;
  int value = 12345;

  int ret = s21_from_int_to_decimal(value, &result);

  ck_assert_int_eq(ret, 0);
  ck_assert_int_eq(result.bits[0], 12345);
  ck_assert_int_eq(result.bits[1], 0);
  ck_assert_int_eq(result.bits[2], 0);
  ck_assert_int_eq(s21_get_sign(&result), 0);
}
END_TEST

START_TEST(from_int_to_decimal_negative) {
  s21_decimal result;
  int value = -67890;

  int ret = s21_from_int_to_decimal(value, &result);

  ck_assert_int_eq(ret, 0);
  ck_assert_int_eq(result.bits[0], 67890);
  ck_assert_int_eq(result.bits[1], 0);
  ck_assert_int_eq(result.bits[2], 0);
  ck_assert_int_eq(s21_get_sign(&result), 1);
}
END_TEST

START_TEST(from_int_to_decimal_zero) {
  s21_decimal result;
  int value = 0;

  int ret = s21_from_int_to_decimal(value, &result);

  ck_assert_int_eq(ret, 0);
  ck_assert_int_eq(result.bits[0], 0);
  ck_assert_int_eq(result.bits[1], 0);
  ck_assert_int_eq(result.bits[2], 0);
  ck_assert_int_eq(s21_get_sign(&result), 0);
}
END_TEST

START_TEST(from_int_to_decimal_int_max) {
  s21_decimal result;
  int value = S21_INT_MAX;

  int ret = s21_from_int_to_decimal(value, &result);

  ck_assert_int_eq(ret, 0);
  ck_assert_int_eq(result.bits[0], S21_INT_MAX);
  ck_assert_int_eq(result.bits[1], 0);
  ck_assert_int_eq(result.bits[2], 0);
  ck_assert_int_eq(s21_get_sign(&result), 0);
}
END_TEST

START_TEST(from_int_to_decimal_int_min) {
  s21_decimal result;
  int value = S21_INT_MIN;

  int ret = s21_from_int_to_decimal(value, &result);

  ck_assert_int_eq(ret, 0);
  ck_assert_uint_eq(result.bits[0], (unsigned int)S21_INT_MAX + 1);
  ck_assert_int_eq(result.bits[1], 0);
  ck_assert_int_eq(result.bits[2], 0);
  ck_assert_int_eq(s21_get_sign(&result), 1);
}
END_TEST

START_TEST(from_int_to_decimal_null_ptr) {
  int ret = s21_from_int_to_decimal(123, NULL);
  ck_assert_int_eq(ret, 1);
}
END_TEST

#pragma endregion from_int_to_decimal

#pragma region from_float_to_decimal

START_TEST(from_float_to_decimal_positive) {
  s21_decimal result;
  float value = 123.456f;

  int ret = s21_from_float_to_decimal(value, &result);

  ck_assert_int_eq(ret, 0);
  ck_assert_int_eq(result.bits[0], 123456);
}
END_TEST

START_TEST(from_float_to_decimal_negative) {
  s21_decimal result;
  float value = -789.123f;

  int ret = s21_from_float_to_decimal(value, &result);

  ck_assert_int_eq(ret, 0);
  ck_assert_int_eq(s21_get_sign(&result), 1);
  ck_assert_int_eq(result.bits[0], 789123);
}
END_TEST

START_TEST(from_float_to_decimal_zero) {
  s21_decimal result;
  float value = 0.0f;

  int ret = s21_from_float_to_decimal(value, &result);

  ck_assert_int_eq(ret, 0);
  ck_assert_int_eq(s21_get_sign(&result), 0);
  ck_assert_int_eq(result.bits[0], 0);
  ck_assert_int_eq(result.bits[1], 0);
  ck_assert_int_eq(result.bits[2], 0);
}
END_TEST

START_TEST(from_float_to_decimal_small_positive) {
  s21_decimal result;
  float value = 0.000001f;

  int ret = s21_from_float_to_decimal(value, &result);

  ck_assert_int_eq(ret, 0);
  ck_assert_int_eq(s21_get_sign(&result), 0);
  ck_assert_int_eq(result.bits[0], 1);
}
END_TEST

START_TEST(from_float_to_decimal_small_negative) {
  s21_decimal result;
  float value = -0.000001f;

  int ret = s21_from_float_to_decimal(value, &result);

  ck_assert_int_eq(ret, 0);
  ck_assert_int_eq(s21_get_sign(&result), 1);
  ck_assert_int_eq(result.bits[0], 1);
}
END_TEST

START_TEST(from_float_to_decimal_large_number) {
  s21_decimal result;
  float value = 1e20f;

  int ret = s21_from_float_to_decimal(value, &result);

  ck_assert_int_eq(ret, 0);
  ck_assert_int_eq(s21_get_sign(&result), 0);
}
END_TEST

START_TEST(from_float_to_decimal_overflow) {
  s21_decimal result;
  float value = FLT_MAX;

  int ret = s21_from_float_to_decimal(value, &result);

  ck_assert_int_eq(ret, 1);
  ck_assert_int_eq(result.bits[0], 0);
  ck_assert_int_eq(result.bits[1], 0);
  ck_assert_int_eq(result.bits[2], 0);
  ck_assert_int_eq(result.bits[3], 0);
}
END_TEST

START_TEST(from_float_to_decimal_infinity) {
  s21_decimal result;
  float value = 1.0f / 0.0f;

  int ret = s21_from_float_to_decimal(value, &result);

  ck_assert_int_eq(ret, 1);
}
END_TEST

START_TEST(from_float_to_decimal_nan) {
  s21_decimal result;
  float value = NAN;

  int ret = s21_from_float_to_decimal(value, &result);

  ck_assert_int_eq(ret, 1);
}
END_TEST

START_TEST(from_float_to_decimal_null_ptr) {
  int ret = s21_from_float_to_decimal(123.45f, NULL);
  ck_assert_int_eq(ret, 1);
}
END_TEST

#pragma endregion from_float_to_decimal

#pragma region from_decimal_to_int
START_TEST(from_decimal_to_int_positive) {
  s21_decimal src;
  s21_from_int_to_decimal(12345, &src);
  int result;

  int ret = s21_from_decimal_to_int(src, &result);

  ck_assert_int_eq(ret, 0);
  ck_assert_int_eq(result, 12345);
}
END_TEST

START_TEST(from_decimal_to_int_negative) {
  s21_decimal src;
  s21_from_int_to_decimal(-67890, &src);
  int result;

  int ret = s21_from_decimal_to_int(src, &result);

  ck_assert_int_eq(ret, 0);
  ck_assert_int_eq(result, -67890);
}
END_TEST

START_TEST(from_decimal_to_int_zero) {
  s21_decimal src;
  s21_from_int_to_decimal(0, &src);
  int result;

  int ret = s21_from_decimal_to_int(src, &result);

  ck_assert_int_eq(ret, 0);
  ck_assert_int_eq(result, 0);
}
END_TEST

START_TEST(from_decimal_to_int_with_fraction) {
  s21_decimal src;
  s21_from_float_to_decimal(123.456f, &src);
  // s21_print_decimal(&src);
  int result;

  int ret = s21_from_decimal_to_int(src, &result);

  ck_assert_int_eq(ret, 0);
  ck_assert_int_eq(result, 123);
}
END_TEST

START_TEST(from_decimal_to_int_negative_with_fraction) {
  s21_decimal src;
  s21_from_float_to_decimal(-45.678f, &src);
  // s21_print_decimal(&src);
  int result;

  int ret = s21_from_decimal_to_int(src, &result);

  ck_assert_int_eq(ret, 0);
  ck_assert_int_eq(result, -45);
}
END_TEST

START_TEST(from_decimal_to_int_round_down) {
  s21_decimal src;
  // 0.9 должно превратиться в 0
  s21_from_float_to_decimal(0.9f, &src);
  int result;

  int ret = s21_from_decimal_to_int(src, &result);

  ck_assert_int_eq(ret, 0);
  ck_assert_int_eq(result, 0);
}
END_TEST

START_TEST(from_decimal_to_int_null_ptr) {
  s21_decimal src;
  s21_from_int_to_decimal(123, &src);

  int ret = s21_from_decimal_to_int(src, NULL);
  ck_assert_int_eq(ret, 1);
}
END_TEST

#pragma endregion from_decimal_to_int

#pragma region from_decimal_to_float
START_TEST(from_decimal_to_float_positive) {
  s21_decimal src;
  float original = 123.456f;
  s21_from_float_to_decimal(original, &src);
  float result;

  int ret = s21_from_decimal_to_float(src, &result);

  ck_assert_int_eq(ret, 0);
  ck_assert_float_eq_tol(result, original, 1e-6);
}
END_TEST

START_TEST(from_decimal_to_float_negative) {
  s21_decimal src;
  float original = -789.123f;
  s21_from_float_to_decimal(original, &src);
  float result;

  int ret = s21_from_decimal_to_float(src, &result);

  ck_assert_int_eq(ret, 0);
  ck_assert_float_eq_tol(result, original, 1e-6);
}
END_TEST

START_TEST(from_decimal_to_float_zero) {
  s21_decimal src;
  float original = 0.0f;
  s21_from_float_to_decimal(original, &src);
  float result;

  int ret = s21_from_decimal_to_float(src, &result);

  ck_assert_int_eq(ret, 0);
  ck_assert_float_eq(result, original);
}
END_TEST

START_TEST(from_decimal_to_float_small_number) {
  s21_decimal src;
  float original = 0.000123f;
  s21_from_float_to_decimal(original, &src);
  float result;

  int ret = s21_from_decimal_to_float(src, &result);

  ck_assert_int_eq(ret, 0);
  ck_assert_float_eq_tol(result, original, 1e-9);
}
END_TEST

START_TEST(from_decimal_to_float_large_number) {
  s21_decimal src;
  float original = 1e10f;
  s21_from_float_to_decimal(original, &src);
  float result;

  int ret = s21_from_decimal_to_float(src, &result);

  ck_assert_int_eq(ret, 0);
  ck_assert_float_eq_tol(result, original, 1e-3);
}
END_TEST

START_TEST(from_decimal_to_float_precision) {
  s21_decimal src;
  // Число с 7 значащими цифрами (максимум для float)
  float original = 123.4567f;
  s21_from_float_to_decimal(original, &src);
  float result;

  int ret = s21_from_decimal_to_float(src, &result);

  ck_assert_int_eq(ret, 0);
  ck_assert_float_eq_tol(result, original, 1e-6);
}
END_TEST

START_TEST(from_decimal_to_float_null_ptr) {
  s21_decimal src;
  s21_from_int_to_decimal(123, &src);

  int ret = s21_from_decimal_to_float(src, NULL);
  ck_assert_int_eq(ret, 1);
}
END_TEST

#pragma endregion from_decimal_to_float

Suite* s21_convert_suite(void) {
  Suite* result = suite_create("Convertation functions tests");
  TCase* t_int_decimal = tcase_create("From int to decimal convertation");
  TCase* t_float_decimal = tcase_create("From float to decimal convertation");
  TCase* t_decimal_int = tcase_create("From decimal to int convertation");
  TCase* t_decimal_float = tcase_create("From decimal to float convertation");

  tcase_add_test(t_int_decimal, from_int_to_decimal_positive);
  tcase_add_test(t_int_decimal, from_int_to_decimal_negative);
  tcase_add_test(t_int_decimal, from_int_to_decimal_zero);
  tcase_add_test(t_int_decimal, from_int_to_decimal_int_max);
  tcase_add_test(t_int_decimal, from_int_to_decimal_int_min);
  tcase_add_test(t_int_decimal, from_int_to_decimal_null_ptr);
  tcase_set_timeout(t_int_decimal, 1);

  tcase_add_test(t_float_decimal, from_float_to_decimal_positive);
  tcase_add_test(t_float_decimal, from_float_to_decimal_negative);
  tcase_add_test(t_float_decimal, from_float_to_decimal_zero);
  tcase_add_test(t_float_decimal, from_float_to_decimal_small_positive);
  tcase_add_test(t_float_decimal, from_float_to_decimal_small_negative);
  tcase_add_test(t_float_decimal, from_float_to_decimal_large_number);
  tcase_add_test(t_float_decimal, from_float_to_decimal_overflow);
  tcase_add_test(t_float_decimal, from_float_to_decimal_infinity);
  tcase_add_test(t_float_decimal, from_float_to_decimal_null_ptr);
  tcase_add_test(t_float_decimal, from_float_to_decimal_nan);
  tcase_set_timeout(t_float_decimal, 1);

  tcase_add_test(t_decimal_int, from_decimal_to_int_positive);
  tcase_add_test(t_decimal_int, from_decimal_to_int_negative);
  tcase_add_test(t_decimal_int, from_decimal_to_int_zero);
  tcase_add_test(t_decimal_int, from_decimal_to_int_with_fraction);
  tcase_add_test(t_decimal_int, from_decimal_to_int_negative_with_fraction);
  tcase_add_test(t_decimal_int, from_decimal_to_int_round_down);
  tcase_add_test(t_decimal_int, from_decimal_to_int_null_ptr);
  tcase_set_timeout(t_decimal_int, 1);

  tcase_add_test(t_decimal_float, from_decimal_to_float_positive);
  tcase_add_test(t_decimal_float, from_decimal_to_float_negative);
  tcase_add_test(t_decimal_float, from_decimal_to_float_zero);
  tcase_add_test(t_decimal_float, from_decimal_to_float_large_number);
  tcase_add_test(t_decimal_float, from_decimal_to_float_small_number);
  tcase_add_test(t_decimal_float, from_decimal_to_float_precision);
  tcase_add_test(t_decimal_float, from_decimal_to_float_null_ptr);
  tcase_set_timeout(t_decimal_float, 1);

  suite_add_tcase(result, t_int_decimal);
  suite_add_tcase(result, t_float_decimal);
  suite_add_tcase(result, t_decimal_int);
  suite_add_tcase(result, t_decimal_float);
  return result;
}