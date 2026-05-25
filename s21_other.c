#include "s21_decimal.h"
#include "s21_lib_utils.h"

int s21_floor(s21_decimal value, s21_decimal* result) {
  int flag = 0;
  if (!result || !s21_validate_decimal(value)) {
    flag = 1;
  } else {
    int scale = s21_get_scale(&value);
    int sign = s21_get_sign(&value);

    if (scale == 0) {
      *result = value;
    } else {
      s21_truncate(value, result);

      s21_decimal fractional_part;
      s21_sub(value, *result, &fractional_part);

      if (sign == 1 && !s21_is_zero(fractional_part)) {
        s21_decimal one = {{1, 0, 0, 0x80000000}};
        s21_add(*result, one, result);
      }

      if (s21_is_zero(*result)) {
        s21_set_sign(result, 0);
      }
    }
  }
  return flag;
}
int s21_round(s21_decimal value, s21_decimal* result) {
  int err = 0;
  if (result == NULL) {
    err = 1;
  } else {
    s21_decimal trunc_val;
    int truncate_status = s21_truncate(value, &trunc_val);

    if (truncate_status != 0) {
      err = 1;
    } else if (s21_is_equal(value, trunc_val)) {
      *result = trunc_val;
    }

    else {
      s21_decimal zero_five = {{5, 0, 0, 1 << 16}};
      s21_get_sign(&value) ? s21_sub(value, zero_five, &value)
                           : s21_add(value, zero_five, &value);
      s21_truncate(value, result);
    }
  }

  return err;
}

int s21_truncate(s21_decimal value, s21_decimal* result) {
  if (result == NULL) return 1;

  *result = value;
  int scale = s21_get_scale(result);

  unsigned int devisor = s21_power_uint(10, scale);
  s21_divide_by_uint(result, devisor);

  s21_set_scale(result, 0);
  return 0;
}
int s21_negate(s21_decimal value, s21_decimal* result) {
  if (result == NULL) return 1;

  *result = value;

  int current_sign = s21_get_sign(result);
  s21_set_sign(result, !current_sign);

  return 0;
}