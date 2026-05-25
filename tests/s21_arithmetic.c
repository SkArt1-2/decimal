#include "s21_lib_utils.h"

int s21_add(s21_decimal value_1, s21_decimal value_2, s21_decimal* result) {
  if (!result) return 1;
  s21_reset(result);
  s21_normalize(&value_1, &value_2);

  int sign1 = s21_get_sign(&value_1);
  int sign2 = s21_get_sign(&value_2);
  int scale = s21_get_scale(&value_1);
  int status = S21_OK;

  if (sign1 == sign2) {
    int overflow = s21_add_mantissa(value_1, value_2, result);
    s21_set_sign(result, sign1);
    s21_set_scale(result, scale);
    if (overflow) {
      status = (sign1 == 0) ? S21_INF : S21_NEG_INF;
      s21_reset(result);
    }
  } else {
    int cmp = s21_is_greater_mantissa(value_1, value_2);
    if (cmp) {
      s21_sub_mantissa(value_1, value_2, result);
      s21_set_sign(result, sign1);
    } else {
      s21_is_greater_mantissa(value_2, value_1)
          ? s21_sub_mantissa(value_2, value_1, result)
          : s21_sub_mantissa(value_1, value_2, result);
      s21_set_sign(result, sign2);
    }
    s21_set_scale(result, scale);
  }
  return status;
}

int s21_sub(s21_decimal value_1, s21_decimal value_2, s21_decimal* result) {
  int sign2 = s21_get_sign(&value_2);
  s21_set_sign(&value_2, !sign2);
  return s21_add(value_1, value_2, result);
}

int s21_div(s21_decimal value_1, s21_decimal value_2, s21_decimal* result) {
  if (!result) return S21_NAN;
  s21_reset(result);
  if (s21_is_zero(value_2)) return S21_NAN;
  if (s21_is_zero(value_1)) {
    return S21_OK;
  }

  int sign = s21_get_sign(&value_1) ^ s21_get_sign(&value_2);
  int scale = 0;

  s21_normalize(&value_1, &value_2);

  s21_decimal remainder = {0};
  s21_decimal temp_res = {0};

  s21_div_integer(value_1, value_2, &temp_res, &remainder);
  *result = temp_res;

  int status = s21_div_calc_fractional(result, &remainder, value_2, &scale);

  if (!status && !s21_is_zero(remainder)) {
    s21_apply_bankers_rounding(result, remainder, value_2);
  }

  if (status == S21_INF) {
    s21_reset(result);
    return (sign) ? S21_NEG_INF : S21_INF;
  }

  s21_set_sign(result, sign);
  s21_set_scale(result, scale);

  return S21_OK;
}

int s21_mul(s21_decimal value_1, s21_decimal value_2, s21_decimal* result) {
  if (!result) return S21_NAN;
  s21_reset(result);
  int res = S21_OK;
  int sign = s21_get_sign(&value_1) ^ s21_get_sign(&value_2);
  int scale = s21_get_scale(&value_1) + s21_get_scale(&value_2);

  if (scale > 28) {
    res = (sign) ? S21_NEG_INF : S21_INF;
  } else {
    for (int i = 0; i < 96; i++) {
      if (s21_get_bit(value_2, i)) {
        s21_decimal shifted = value_1;
        if (s21_shift_left(&shifted, i)) {
          res = (sign) ? S21_NEG_INF : S21_INF;
          break;
        }
        if (s21_add_mantissa(*result, shifted, result)) {
          res = (sign) ? S21_NEG_INF : S21_INF;
          break;
        }
      }
    }
    if (res == S21_OK) {
      s21_set_sign(result, sign);
      s21_set_scale(result, scale);
    } else {
      s21_reset(result);
    }
  }
  return res;
}