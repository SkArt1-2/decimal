#include "tests.h"

// ==================== s21_floor tests ====================

START_TEST(test_floor_positive_with_scale) {
  s21_decimal value = {{123456, 0, 0, 0x00030000}};  // 123.456
  s21_decimal result = {{0}};

  ck_assert_int_eq(s21_floor(value, &result), 0);
  ck_assert_uint_eq(result.bits[0], 123);
  ck_assert_uint_eq(result.bits[3], 0);
}
END_TEST

START_TEST(test_floor_negative_with_scale) {
  s21_decimal value = {{123456, 0, 0, 0x80030000}};  // -123.456
  s21_decimal result = {{0}};

  ck_assert_int_eq(s21_floor(value, &result), 0);
  ck_assert_uint_eq(result.bits[0], 124);  // floor(-123.456) = -124
  ck_assert_uint_eq(result.bits[3], 0x80000000);
}
END_TEST

START_TEST(test_floor_zero_scale) {
  s21_decimal value = {{12345, 0, 0, 0}};  // 12345
  s21_decimal result = {{0}};

  ck_assert_int_eq(s21_floor(value, &result), 0);
  ck_assert_uint_eq(result.bits[0], 12345);
  ck_assert_uint_eq(result.bits[3], 0);
}
END_TEST

START_TEST(test_floor_positive_fraction_round_down) {
  s21_decimal value = {{123, 0, 0, 0x00010000}};  // 12.3
  s21_decimal result = {{0}};

  ck_assert_int_eq(s21_floor(value, &result), 0);
  ck_assert_uint_eq(result.bits[0], 12);
  ck_assert_uint_eq(result.bits[3], 0);
}
END_TEST

START_TEST(test_floor_negative_fraction_round_down) {
  s21_decimal value = {{123, 0, 0, 0x80010000}};  // -12.3
  s21_decimal result = {{0}};

  ck_assert_int_eq(s21_floor(value, &result), 0);
  ck_assert_uint_eq(result.bits[0], 13);  // floor(-12.3) = -13
  ck_assert_uint_eq(result.bits[3], 0x80000000);
}
END_TEST

START_TEST(test_floor_exact_integer_with_scale) {
  s21_decimal value = {{1200, 0, 0, 0x00020000}};  // 12.00
  s21_decimal result = {{0}};

  ck_assert_int_eq(s21_floor(value, &result), 0);
  ck_assert_uint_eq(result.bits[0], 12);
  ck_assert_uint_eq(result.bits[3], 0);
}
END_TEST

START_TEST(test_floor_negative_exact_integer_with_scale) {
  s21_decimal value = {{1200, 0, 0, 0x80020000}};  // -12.00
  s21_decimal result = {{0}};

  ck_assert_int_eq(s21_floor(value, &result), 0);
  ck_assert_uint_eq(result.bits[0], 12);  // floor(-12.00) = -12
  ck_assert_uint_eq(result.bits[3], 0x80000000);
}
END_TEST

START_TEST(test_floor_large_number) {
  s21_decimal value = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0}};
  s21_decimal result = {{0}};

  ck_assert_int_eq(s21_floor(value, &result), 0);
  ck_assert_uint_eq(result.bits[0], 0xFFFFFFFF);
  ck_assert_uint_eq(result.bits[1], 0xFFFFFFFF);
  ck_assert_uint_eq(result.bits[2], 0xFFFFFFFF);
  ck_assert_uint_eq(result.bits[3], 0);
}
END_TEST

START_TEST(test_floor_negative_large_number) {
  s21_decimal value = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x80000000}};
  s21_decimal result = {{0}};

  ck_assert_int_eq(s21_floor(value, &result), 0);
  ck_assert_uint_eq(result.bits[0], 0xFFFFFFFF);
  ck_assert_uint_eq(result.bits[1], 0xFFFFFFFF);
  ck_assert_uint_eq(result.bits[2], 0xFFFFFFFF);
  ck_assert_uint_eq(result.bits[3], 0x80000000);
}
END_TEST

START_TEST(test_floor_small_fraction) {
  s21_decimal value = {{1, 0, 0, 0x00050000}};  // 0.00001
  s21_decimal result = {{0}};

  ck_assert_int_eq(s21_floor(value, &result), 0);
  ck_assert_uint_eq(result.bits[0], 0);
  ck_assert_uint_eq(result.bits[3], 0);
}
END_TEST

START_TEST(test_floor_negative_small_fraction) {
  s21_decimal value = {{1, 0, 0, 0x80050000}};  // -0.00001
  s21_decimal result = {{0}};

  ck_assert_int_eq(s21_floor(value, &result), 0);
  ck_assert_uint_eq(result.bits[0], 1);  // floor(-0.00001) = -1
  ck_assert_uint_eq(result.bits[3], 0x80000000);
}
END_TEST

START_TEST(test_floor_zero) {
  s21_decimal value = {{0, 0, 0, 0x00020000}};  // 0.00
  s21_decimal result = {{0}};

  ck_assert_int_eq(s21_floor(value, &result), 0);
  ck_assert_uint_eq(result.bits[0], 0);
  ck_assert_uint_eq(result.bits[3], 0);
}
END_TEST

START_TEST(test_floor_negative_zero) {
  s21_decimal value = {{0, 0, 0, 0x80020000}};  // -0.00
  s21_decimal result = {{0}};
  ck_assert_int_eq(s21_floor(value, &result), 0);
  ck_assert_uint_eq(result.bits[0], 0);  // должен быть 0
  ck_assert_uint_eq(result.bits[3], 0);  // знак должен быть сброшен
}
END_TEST

START_TEST(test_floor_null_result) {
  s21_decimal value = {{123, 0, 0, 0x00010000}};

  ck_assert_int_eq(s21_floor(value, NULL), 1);
}
END_TEST

START_TEST(test_floor_invalid_decimal) {
  s21_decimal value = {{123, 0, 0, 0x001D0000}};  // scale = 29 (invalid)
  s21_decimal result = {{0}};

  ck_assert_int_eq(s21_floor(value, &result), 1);
}
END_TEST

// ==================== s21_round tests ====================

START_TEST(test_round_simple_positive_half) {
  s21_decimal value = {{5, 0, 0, 0x00010000}};  // 0.5
  s21_decimal result = {{0}};

  ck_assert_int_eq(s21_round(value, &result), 0);
  ck_assert_uint_eq(result.bits[0], 1);  // 0.5 → 1
  ck_assert_uint_eq(result.bits[3], 0);
}
END_TEST

START_TEST(test_round_simple_negative_half) {
  s21_decimal value = {{5, 0, 0, 0x80010000}};  // -0.5
  s21_decimal result = {{0}};

  ck_assert_int_eq(s21_round(value, &result), 0);
  ck_assert_uint_eq(result.bits[0], 1);  // -0.5 → -1
  ck_assert_uint_eq(result.bits[3], 0x80000000);
}
END_TEST

START_TEST(test_round_positive_exact_half) {
  s21_decimal value = {{50, 0, 0, 0x00020000}};  // 0.50
  s21_decimal result = {{0}};

  ck_assert_int_eq(s21_round(value, &result), 0);
  ck_assert_uint_eq(result.bits[0], 1);  // 0.50 → 1
  ck_assert_uint_eq(result.bits[3], 0);
}
END_TEST

START_TEST(test_round_positive_exact_half_even_number) {
  s21_decimal value = {{25, 0, 0, 0x00010000}};  // 2.5
  s21_decimal result = {{0}};

  ck_assert_int_eq(s21_round(value, &result), 0);
  ck_assert_uint_eq(result.bits[0], 3);  // 2.5 → 3
  ck_assert_uint_eq(result.bits[3], 0);
}
END_TEST

START_TEST(test_round_positive_exact_half_odd_number) {
  s21_decimal value = {{35, 0, 0, 0x00010000}};  // 3.5
  s21_decimal result = {{0}};

  ck_assert_int_eq(s21_round(value, &result), 0);
  ck_assert_uint_eq(result.bits[0], 4);  // 3.5 → 4
  ck_assert_uint_eq(result.bits[3], 0);
}
END_TEST

START_TEST(test_round_negative_exact_half_even_number) {
  s21_decimal value = {{25, 0, 0, 0x80010000}};  // -2.5
  s21_decimal result = {{0}};

  ck_assert_int_eq(s21_round(value, &result), 0);
  ck_assert_uint_eq(result.bits[0], 3);  // -2.5 → -3
  ck_assert_uint_eq(result.bits[3], 0x80000000);
}
END_TEST

START_TEST(test_round_negative_exact_half_odd_number) {
  s21_decimal value = {{35, 0, 0, 0x80010000}};  // -3.5
  s21_decimal result = {{0}};

  ck_assert_int_eq(s21_round(value, &result), 0);
  ck_assert_uint_eq(result.bits[0], 4);  // -3.5 → -4
  ck_assert_uint_eq(result.bits[3], 0x80000000);
}
END_TEST

START_TEST(test_round_positive_just_under_half) {
  s21_decimal value = {{499, 0, 0, 0x00030000}};  // 0.499
  s21_decimal result = {{0}};

  ck_assert_int_eq(s21_round(value, &result), 0);
  ck_assert_uint_eq(result.bits[0], 0);  // 0.499 → 0
  ck_assert_uint_eq(result.bits[3], 0);
}
END_TEST

START_TEST(test_round_positive_just_over_half) {
  s21_decimal value = {{501, 0, 0, 0x00030000}};  // 0.501
  s21_decimal result = {{0}};

  ck_assert_int_eq(s21_round(value, &result), 0);
  ck_assert_uint_eq(result.bits[0], 1);  // 0.501 → 1
  ck_assert_uint_eq(result.bits[3], 0);
}
END_TEST

START_TEST(test_round_large_precision) {
  s21_decimal value = {{999999, 0, 0, 0x00060000}};  // 0.999999
  s21_decimal result = {{0}};

  ck_assert_int_eq(s21_round(value, &result), 0);
  ck_assert_uint_eq(result.bits[0], 1);  // 0.999999 → 1
  ck_assert_uint_eq(result.bits[3], 0);
}
END_TEST
// ==================== s21_truncate tests ====================

START_TEST(test_truncate_positive_with_scale) {
  s21_decimal value = {{123456, 0, 0, 0x00030000}};  // 123.456
  s21_decimal result = {{0}};

  ck_assert_int_eq(s21_truncate(value, &result), 0);
  ck_assert_uint_eq(result.bits[0], 123);
  ck_assert_uint_eq(s21_get_scale(&result), 0);
}
END_TEST

START_TEST(test_truncate_negative_with_scale) {
  s21_decimal value = {{123456, 0, 0, 0x80030000}};  // -123.456
  s21_decimal result = {{0}};
  ck_assert_int_eq(s21_truncate(value, &result), 0);
  ck_assert_uint_eq(result.bits[0], 123);
  ck_assert_uint_eq(s21_get_scale(&result), 0);
  ck_assert_int_eq(s21_get_sign(&result), 1);
}
END_TEST

START_TEST(test_truncate_zero_scale) {
  s21_decimal value = {{12345, 0, 0, 0}};
  s21_decimal result = {{0}};

  ck_assert_int_eq(s21_truncate(value, &result), 0);
  ck_assert_uint_eq(result.bits[0], 12345);
  ck_assert_uint_eq(s21_get_scale(&result), 0);
}
END_TEST

START_TEST(test_truncate_small_fraction) {
  s21_decimal value = {{1, 0, 0, 0x00050000}};  // 0.00001
  s21_decimal result = {{0}};

  ck_assert_int_eq(s21_truncate(value, &result), 0);
  ck_assert_uint_eq(result.bits[0], 0);
  ck_assert_uint_eq(s21_get_scale(&result), 0);
}
END_TEST

START_TEST(test_truncate_negative_small_fraction) {
  s21_decimal value = {{1, 0, 0, 0x80050000}};  // -0.00001
  s21_decimal result = {{0}};

  ck_assert_int_eq(s21_truncate(value, &result), 0);
  ck_assert_uint_eq(result.bits[0], 0);
  ck_assert_uint_eq(s21_get_scale(&result), 0);
  ck_assert_int_eq(s21_get_sign(&result), 1);
}
END_TEST

START_TEST(test_truncate_exact_integer_with_scale) {
  s21_decimal value = {{1200, 0, 0, 0x00020000}};  // 12.00
  s21_decimal result = {{0}};

  ck_assert_int_eq(s21_truncate(value, &result), 0);
  ck_assert_uint_eq(result.bits[0], 12);
  ck_assert_uint_eq(s21_get_scale(&result), 0);
}
END_TEST

START_TEST(test_truncate_large_number_with_scale) {
  s21_decimal value = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x00050000}};
  s21_decimal result = {{0}};

  int status = s21_truncate(value, &result);
  ck_assert_int_eq(status, 0);
  ck_assert_uint_eq(s21_get_scale(&result), 0);
}
END_TEST

START_TEST(test_truncate_null_result) {
  s21_decimal value = {{123, 0, 0, 0x00010000}};

  ck_assert_int_eq(s21_truncate(value, NULL), 1);
}
END_TEST

// ==================== s21_negate tests ====================

START_TEST(test_negate_positive_to_negative) {
  s21_decimal value = {{12345, 0, 0, 0}};
  s21_decimal result = {{0}};

  ck_assert_int_eq(s21_negate(value, &result), 0);
  ck_assert_uint_eq(result.bits[0], 12345);
  ck_assert_int_eq(s21_get_sign(&result), 1);
}
END_TEST

START_TEST(test_negate_negative_to_positive) {
  s21_decimal value = {{12345, 0, 0, 0x80000000}};
  s21_decimal result = {{0}};

  ck_assert_int_eq(s21_negate(value, &result), 0);
  ck_assert_uint_eq(result.bits[0], 12345);
  ck_assert_int_eq(s21_get_sign(&result), 0);
}
END_TEST

START_TEST(test_negate_zero) {
  s21_decimal value = {{0, 0, 0, 0}};  // +0
  s21_decimal result = {{0}};

  ck_assert_int_eq(s21_negate(value, &result), 0);
  ck_assert_uint_eq(result.bits[0], 0);
  ck_assert_int_eq(s21_get_sign(&result), 1);  // +0 → -0, знак должен стать 1
}
END_TEST

START_TEST(test_negate_negative_zero) {
  s21_decimal value = {{0, 0, 0, 0x80000000}};
  s21_decimal result = {{0}};

  ck_assert_int_eq(s21_negate(value, &result), 0);
  ck_assert_uint_eq(result.bits[0], 0);
  ck_assert_int_eq(s21_get_sign(&result), 0);  // должно остаться 0
}
END_TEST

START_TEST(test_negate_with_scale) {
  s21_decimal value = {{123456, 0, 0, 0x00030000}};
  s21_decimal result = {{0}};

  ck_assert_int_eq(s21_negate(value, &result), 0);
  ck_assert_uint_eq(result.bits[0], 123456);
  ck_assert_int_eq(s21_get_scale(&result), 3);
  ck_assert_int_eq(s21_get_sign(&result), 1);
}
END_TEST

START_TEST(test_negate_negative_with_scale) {
  s21_decimal value = {{123456, 0, 0, 0x80030000}};
  s21_decimal result = {{0}};

  ck_assert_int_eq(s21_negate(value, &result), 0);
  ck_assert_uint_eq(result.bits[0], 123456);
  ck_assert_int_eq(s21_get_scale(&result), 3);
  ck_assert_int_eq(s21_get_sign(&result), 0);
}
END_TEST

START_TEST(test_negate_max_value) {
  s21_decimal value = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0}};
  s21_decimal result = {{0}};

  ck_assert_int_eq(s21_negate(value, &result), 0);
  ck_assert_uint_eq(result.bits[0], 0xFFFFFFFF);
  ck_assert_uint_eq(result.bits[1], 0xFFFFFFFF);
  ck_assert_uint_eq(result.bits[2], 0xFFFFFFFF);
  ck_assert_int_eq(s21_get_sign(&result), 1);
}
END_TEST
START_TEST(test_negate_max_negative_value) {
  s21_decimal value = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x80000000}};
  s21_decimal result = {{0}};

  ck_assert_int_eq(s21_negate(value, &result), 0);
  ck_assert_uint_eq(result.bits[0], 0xFFFFFFFF);
  ck_assert_uint_eq(result.bits[1], 0xFFFFFFFF);
  ck_assert_uint_eq(result.bits[2], 0xFFFFFFFF);
  ck_assert_int_eq(s21_get_sign(&result), 0);
}
END_TEST

START_TEST(test_negate_null_result) {
  s21_decimal value = {{12345, 0, 0, 0}};

  ck_assert_int_eq(s21_negate(value, NULL), 1);
}
END_TEST

// ==================== Combination tests ====================

START_TEST(test_combination_floor_round_truncate) {
  s21_decimal value = {{789, 0, 0, 0x00020000}};  // 7.89
  s21_decimal floor_result = {{0}};
  s21_decimal round_result = {{0}};
  s21_decimal truncate_result = {{0}};

  ck_assert_int_eq(s21_floor(value, &floor_result), 0);
  ck_assert_int_eq(s21_round(value, &round_result), 0);
  ck_assert_int_eq(s21_truncate(value, &truncate_result), 0);

  ck_assert_uint_eq(floor_result.bits[0], 7);
  ck_assert_uint_eq(round_result.bits[0], 8);
  ck_assert_uint_eq(truncate_result.bits[0], 7);
}
END_TEST

START_TEST(test_combination_negate_and_operations) {
  s21_decimal value = {{123, 0, 0, 0x00010000}};  // 12.3
  s21_decimal negated = {{0}};

  ck_assert_int_eq(s21_negate(value, &negated), 0);
  ck_assert_int_eq(s21_get_sign(&negated), 1);

  s21_decimal floor_result = {{0}};
  s21_decimal round_result = {{0}};
  s21_decimal truncate_result = {{0}};

  ck_assert_int_eq(s21_floor(negated, &floor_result), 0);
  ck_assert_int_eq(s21_round(negated, &round_result), 0);
  ck_assert_int_eq(s21_truncate(negated, &truncate_result), 0);

  ck_assert_uint_eq(floor_result.bits[0], 13);
  ck_assert_int_eq(s21_get_sign(&floor_result), 1);
  ck_assert_uint_eq(round_result.bits[0], 12);
  ck_assert_int_eq(s21_get_sign(&round_result), 1);
  ck_assert_uint_eq(truncate_result.bits[0], 12);
  ck_assert_int_eq(s21_get_sign(&truncate_result), 1);
}
END_TEST

Suite* s21_other_suite(void) {
  Suite* s;
  TCase* tc_core;

  s = suite_create("s21_other_functions");

  tc_core = tcase_create("Core");

  // s21_floor tests
  tcase_add_test(tc_core, test_floor_positive_with_scale);
  tcase_add_test(tc_core, test_floor_negative_with_scale);
  tcase_add_test(tc_core, test_floor_zero_scale);
  tcase_add_test(tc_core, test_floor_positive_fraction_round_down);
  tcase_add_test(tc_core, test_floor_negative_fraction_round_down);
  tcase_add_test(tc_core, test_floor_exact_integer_with_scale);
  tcase_add_test(tc_core, test_floor_negative_exact_integer_with_scale);
  tcase_add_test(tc_core, test_floor_large_number);
  tcase_add_test(tc_core, test_floor_negative_large_number);
  tcase_add_test(tc_core, test_floor_small_fraction);
  tcase_add_test(tc_core, test_floor_negative_small_fraction);
  tcase_add_test(tc_core, test_floor_zero);
  tcase_add_test(tc_core, test_floor_negative_zero);
  tcase_add_test(tc_core, test_floor_null_result);
  tcase_add_test(tc_core, test_floor_invalid_decimal);

  // s21_round tests
  tcase_add_test(tc_core, test_round_simple_positive_half);
  tcase_add_test(tc_core, test_round_simple_negative_half);
  tcase_add_test(tc_core, test_round_positive_exact_half);
  tcase_add_test(tc_core, test_round_positive_exact_half_even_number);
  tcase_add_test(tc_core, test_round_positive_exact_half_odd_number);
  tcase_add_test(tc_core, test_round_negative_exact_half_even_number);
  tcase_add_test(tc_core, test_round_negative_exact_half_odd_number);
  tcase_add_test(tc_core, test_round_positive_just_under_half);
  tcase_add_test(tc_core, test_round_positive_just_over_half);
  tcase_add_test(tc_core, test_round_large_precision);
  // s21_truncate tests
  tcase_add_test(tc_core, test_truncate_positive_with_scale);
  tcase_add_test(tc_core, test_truncate_negative_with_scale);
  tcase_add_test(tc_core, test_truncate_zero_scale);
  tcase_add_test(tc_core, test_truncate_small_fraction);
  tcase_add_test(tc_core, test_truncate_negative_small_fraction);
  tcase_add_test(tc_core, test_truncate_exact_integer_with_scale);
  tcase_add_test(tc_core, test_truncate_large_number_with_scale);
  tcase_add_test(tc_core, test_truncate_null_result);

  // s21_negate tests
  tcase_add_test(tc_core, test_negate_positive_to_negative);
  tcase_add_test(tc_core, test_negate_negative_to_positive);
  tcase_add_test(tc_core, test_negate_zero);
  tcase_add_test(tc_core, test_negate_negative_zero);
  tcase_add_test(tc_core, test_negate_with_scale);
  tcase_add_test(tc_core, test_negate_negative_with_scale);
  tcase_add_test(tc_core, test_negate_max_value);
  tcase_add_test(tc_core, test_negate_max_negative_value);
  tcase_add_test(tc_core, test_negate_null_result);

  // Combination tests
  tcase_add_test(tc_core, test_combination_floor_round_truncate);
  tcase_add_test(tc_core, test_combination_negate_and_operations);

  suite_add_tcase(s, tc_core);

  return s;
}