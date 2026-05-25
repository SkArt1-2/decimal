
#include "s21_lib_utils.h"

int s21_from_int_to_decimal(int src, s21_decimal* dst) {
  if (dst == NULL) return 1;
  for (int i = 0; i < 4; i++) {
    dst->bits[i] = 0;
  }

  int result = 0;

  if (src < 0) {
    result = s21_set_sign(dst, 1);
    if (result == 0) dst->bits[0] = (unsigned int)(-src);
  } else
    dst->bits[0] = (unsigned int)src;

  return result;
}

int s21_from_decimal_to_int(s21_decimal src, int* dst) {
  if (dst == NULL) return 1;
  int result = 0;
  int sign = s21_get_sign(&src);

  s21_decimal tmp;
  s21_truncate(src, &tmp);
  bool is_small_enough =
      tmp.bits[1] != 0 || tmp.bits[2] != 0 || tmp.bits[0] <= S21_INT_MAX;

  if (is_small_enough) {
    *dst = sign ? -(int)tmp.bits[0] : (int)tmp.bits[0];
  } else
    result = 1;

  return result;
}

/*
Уточнение про преобразование числа типа float:

Если числа слишком малы (0 < |x| < 1e-28), возвращай ошибку и значение, равное
0. Если числа слишком велики (|x| > 79,228,162,514,264,337,593,543,950,335) или
равны бесконечности, возвращай ошибку. При обработке числа с типом float
преобразовывай все содержащиеся в нём значимые десятичные цифры. Если таких цифр
больше 7, то значение числа должно округляться к ближайшему, у которого не
больше 7 значимых цифр. Уточнение про преобразование из числа типа decimal в тип
int:

Если в числе типа decimal есть дробная часть, то её следует отбросить (например,
0.9 преобразуется 0).
*/

int s21_from_float_to_decimal(float src, s21_decimal* dst) {
  if (dst == NULL) {
    return 1;
  }

  int error = 0;
  s21_reset(dst);

  if (src == 0.0f) {
    return error;
  }

  if (s21_validate_float_range(src)) {
    return error = 1;
  }

  if (error == 0 && src != 0.0f) {
    char buffer[100];
    s21_format_float_to_string(src, buffer, sizeof(buffer));

    int scale = 0;
    long double mantissa = s21_parse_mantissa_from_string(buffer, &scale);
    int exponent = s21_parse_exponent_from_string(buffer);

    scale -= exponent;
    mantissa = s21_adjust_mantissa_for_scale(&scale, mantissa);

    s21_convert_mantissa_to_bits(mantissa, dst);
    s21_set_scale(dst, scale);
    s21_set_sign(dst, (src < 0.0f) ? 1 : 0);
  }

  return error;
}

int s21_from_decimal_to_float(s21_decimal src, float* dst) {
  if (dst == NULL) {
    return 1;
  }

  int error = 0;
  double value = s21_convert_bits_to_double(src);
  int scale = s21_get_scale(&src);

  value = s21_apply_scale_to_value(value, scale);

  if (s21_get_sign(&src)) {
    value = -value;
  }

  *dst = (float)value;

  return error;
}