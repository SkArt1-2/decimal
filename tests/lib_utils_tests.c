#include <limits.h>

#include "tests.h"

START_TEST(test_validate_decimal_invalid_low_bits) {
  s21_decimal d = {{0, 0, 0, 0x00000001}};
  ck_assert_int_eq(s21_validate_decimal(d), 0);
}
END_TEST

START_TEST(test_validate_decimal_exponent_overflow) {
  s21_decimal d = {{0, 0, 0, (29 << 16)}};
  ck_assert_int_eq(s21_validate_decimal(d), 0);
}
END_TEST

START_TEST(test_validate_decimal_reserved_bits) {
  s21_decimal d = {{0, 0, 0, 0x01000000}};
  ck_assert_int_eq(s21_validate_decimal(d), 0);
}
END_TEST

START_TEST(test_sum_with_uint_carry) {
  s21_decimal d = {{UINT_MAX, 0, 0, 0}};
  s21_sum_with_uint(&d, 1);
  ck_assert_uint_eq(d.bits[0], 0);
  ck_assert_uint_eq(d.bits[1], 1);
}
END_TEST

START_TEST(test_multiply_96_overflow) {
  s21_decimal d = {{UINT_MAX, UINT_MAX, UINT_MAX, 0}};
  ck_assert_int_eq(s21_multiply_96(&d, 2), 1);
}
END_TEST

START_TEST(test_move_bits_right_96) {
  unsigned int bits[3] = {0x2, 0, 0};
  s21_move_96bits_right(bits, 1);
  ck_assert_uint_eq(bits[0], 0x1);
  ck_assert_uint_eq(bits[1], 0);
  ck_assert_uint_eq(bits[2], 0);
}
END_TEST

START_TEST(test_move_bits_left_128) {
  unsigned int bits[4] = {0x1, 0, 0, 0};
  s21_move_128bits_left(bits);
  ck_assert_uint_eq(bits[0], 0x2);
  ck_assert_uint_eq(bits[1], 0);
  ck_assert_uint_eq(bits[2], 0);
  ck_assert_uint_eq(bits[3], 0);
}
END_TEST

START_TEST(test_move_bits_right_128) {
  unsigned int bits[4] = {0, 0, 0, 0x80000000};
  s21_move_128bits_right(bits, 1);
  ck_assert_uint_eq(bits[3], 0x40000000);
  ck_assert_uint_eq(bits[2], 0);
}
END_TEST

START_TEST(test_validate_float_range_small_and_zero) {
  ck_assert_int_eq(s21_validate_float_range(0.0f), 0);
  ck_assert_int_eq(s21_validate_float_range(1e-30f), 1);
}
END_TEST

START_TEST(test_parse_mantissa_and_exponent_without_e) {
  int scale = -1;
  ck_assert_ldouble_eq(s21_parse_mantissa_from_string("123.45", &scale), 0.0L);
  ck_assert_int_eq(scale, 0);
  ck_assert_int_eq(s21_parse_exponent_from_string("123.45"), 0);
}
END_TEST

START_TEST(test_adjust_mantissa_scale_limits) {
  int scale = 30;
  long double mantissa = 1.0L;
  ck_assert_ldouble_eq_tol(s21_adjust_mantissa_for_scale(&scale, mantissa),
                           0.01L, 1e-12);
  ck_assert_int_eq(scale, 28);

  scale = -2;
  mantissa = 1.0L;
  ck_assert_ldouble_eq_tol(s21_adjust_mantissa_for_scale(&scale, mantissa),
                           100.0L, 1e-12);
  ck_assert_int_eq(scale, 0);
}
END_TEST

START_TEST(test_sub_mantissa_with_borrow) {
  s21_decimal a = {{0, 0, 0, 0}};
  s21_decimal b = {{1, 0, 0, 0}};
  s21_decimal res = {{0}};
  s21_sub_mantissa(a, b, &res);
  ck_assert_uint_eq(res.bits[0], UINT_MAX);
}
END_TEST

START_TEST(test_apply_bankers_rounding_tie) {
  s21_decimal result = {{1, 0, 0, 0}};     // odd mantissa
  s21_decimal remainder = {{5, 0, 0, 0}};  // remainder * 2 == value_2
  s21_decimal value_2 = {{10, 0, 0, 0}};
  s21_apply_bankers_rounding(&result, remainder, value_2);
  ck_assert_uint_eq(result.bits[0], 2);
}
END_TEST
START_TEST(test_sum_with_uint_no_carry_basic) {
  s21_decimal d = {{0, 0, 0, 0}};
  s21_sum_with_uint(&d, 42);
  ck_assert_uint_eq(d.bits[0], 42);
  ck_assert_uint_eq(d.bits[1], 0);
  ck_assert_uint_eq(d.bits[2], 0);
}
END_TEST

START_TEST(test_sum_with_uint_single_carry) {
  s21_decimal d = {{UINT_MAX - 10, 0, 0, 0}};
  s21_sum_with_uint(&d, 15);
  ck_assert_uint_eq(d.bits[0],
                    4);  // (UINT_MAX - 10) + 15 = UINT_MAX + 5 = 4 (with carry)
  ck_assert_uint_eq(d.bits[1], 1);  // Carry from bits[0]
  ck_assert_uint_eq(d.bits[2], 0);
}
END_TEST

START_TEST(test_sum_with_uint_double_carry) {
  s21_decimal d = {{UINT_MAX, UINT_MAX, 0, 0}};
  s21_sum_with_uint(&d, 1);
  ck_assert_uint_eq(d.bits[0], 0);  // UINT_MAX + 1 = 0 with carry
  ck_assert_uint_eq(d.bits[1], 0);  // UINT_MAX + carry = 0 with carry
  ck_assert_uint_eq(d.bits[2], 1);  // 0 + carry = 1
}
END_TEST

START_TEST(test_sum_with_uint_triple_carry_max_value) {
  s21_decimal d = {{UINT_MAX, UINT_MAX, UINT_MAX, 0}};
  s21_sum_with_uint(&d, 1);
  ck_assert_uint_eq(d.bits[0], 0);  // UINT_MAX + 1 = 0
  ck_assert_uint_eq(d.bits[1], 0);  // UINT_MAX + carry = 0
  ck_assert_uint_eq(d.bits[2], 0);  // UINT_MAX + carry = 0
  // Note: carry is lost as function only handles 96 bits
}
END_TEST

START_TEST(test_sum_with_uint_zero_to_nonzero) {
  s21_decimal d = {{0, 0, 0, 0}};
  s21_sum_with_uint(&d, 1000);
  ck_assert_uint_eq(d.bits[0], 1000);
  ck_assert_uint_eq(d.bits[1], 0);
  ck_assert_uint_eq(d.bits[2], 0);
}
END_TEST

START_TEST(test_sum_with_uint_mid_word_carry) {
  s21_decimal d = {{UINT_MAX, 0, 0, 0}};
  s21_sum_with_uint(&d, 0);  // Adding 0 should still cause carry check
  ck_assert_uint_eq(d.bits[0], UINT_MAX);
  ck_assert_uint_eq(d.bits[1], 0);
  ck_assert_uint_eq(d.bits[2], 0);
}
END_TEST

START_TEST(test_sum_with_uint_large_number) {
  s21_decimal d = {{1000, 2000, 3000, 0}};
  s21_sum_with_uint(&d, 500);
  ck_assert_uint_eq(d.bits[0], 1500);  // 1000 + 500
  ck_assert_uint_eq(d.bits[1], 2000);  // unchanged
  ck_assert_uint_eq(d.bits[2], 3000);  // unchanged
}
END_TEST

Suite* s21_lib_utils_suite(void) {
  Suite* s;
  TCase* tc_core;

  s = suite_create("s21_lib_utils");
  tc_core = tcase_create("Core");

  tcase_add_test(tc_core, test_validate_decimal_invalid_low_bits);
  tcase_add_test(tc_core, test_validate_decimal_exponent_overflow);
  tcase_add_test(tc_core, test_validate_decimal_reserved_bits);
  tcase_add_test(tc_core, test_sum_with_uint_carry);
  tcase_add_test(tc_core, test_multiply_96_overflow);
  tcase_add_test(tc_core, test_move_bits_right_96);
  tcase_add_test(tc_core, test_move_bits_left_128);
  tcase_add_test(tc_core, test_move_bits_right_128);
  tcase_add_test(tc_core, test_validate_float_range_small_and_zero);
  tcase_add_test(tc_core, test_parse_mantissa_and_exponent_without_e);
  tcase_add_test(tc_core, test_adjust_mantissa_scale_limits);
  tcase_add_test(tc_core, test_sub_mantissa_with_borrow);
  tcase_add_test(tc_core, test_apply_bankers_rounding_tie);
  tcase_add_test(tc_core, test_sum_with_uint_no_carry_basic);
  tcase_add_test(tc_core, test_sum_with_uint_single_carry);
  tcase_add_test(tc_core, test_sum_with_uint_double_carry);
  tcase_add_test(tc_core, test_sum_with_uint_triple_carry_max_value);
  tcase_add_test(tc_core, test_sum_with_uint_zero_to_nonzero);
  tcase_add_test(tc_core, test_sum_with_uint_mid_word_carry);
  tcase_add_test(tc_core, test_sum_with_uint_large_number);

  suite_add_tcase(s, tc_core);
  return s;
}
