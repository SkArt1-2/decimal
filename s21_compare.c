
#include "s21_lib_utils.h"

// переводим в лонг дабл для более простых операций < > ==
static long double s21_decimal_to_long_double(s21_decimal value) {
  // 96-битное целое [0] + [1]*2^32 + [2]*2^64
  long double scantling = 0.0L;
  scantling += (long double)value.bits[0];
  scantling += (long double)value.bits[1] * powl(2.0L, 32);
  scantling += (long double)value.bits[2] * powl(2.0L, 64);

  // учитываем степень, делим на 10^scale
  int scale = (int)s21_get_scale(&value);
  if (scale > 0) {
    scantling /= powl(10.0L, scale);
  }

  // eчитываем знак
  if (s21_get_sign(&value)) {
    scantling = -scantling;
  }

  return scantling;
}

// проверяем равны ли нулю
static int s21_decimal_is_zero(s21_decimal value) {
  return value.bits[0] == 0 && value.bits[1] == 0 && value.bits[2] == 0;
}

int s21_is_equal(s21_decimal value_1, s21_decimal value_2) {
  // нули с разными знаками считаем равными
  if (s21_decimal_is_zero(value_1) && s21_decimal_is_zero(value_2)) {
    return 1;
  }

  long double v1 = s21_decimal_to_long_double(value_1);
  long double v2 = s21_decimal_to_long_double(value_2);

  // находим разность модулей и проверяем на погрешность
  return fabsl(v1 - v2) < 1e-18L;
}

int s21_is_less(s21_decimal value_1, s21_decimal value_2) {
  long double v1 = s21_decimal_to_long_double(value_1);
  long double v2 = s21_decimal_to_long_double(value_2);

  return v1 < v2;
}

int s21_is_greater(s21_decimal value_1, s21_decimal value_2) {
  // меняем порядок меньше, сохраняя логику
  return s21_is_less(value_2, value_1);
}

int s21_is_less_or_equal(s21_decimal value_1, s21_decimal value_2) {
  // добавляем условие
  return s21_is_less(value_1, value_2) || s21_is_equal(value_1, value_2);
}

int s21_is_greater_or_equal(s21_decimal value_1, s21_decimal value_2) {
  // пупупу
  return s21_is_greater(value_1, value_2) || s21_is_equal(value_1, value_2);
}

int s21_is_not_equal(s21_decimal value_1, s21_decimal value_2) {
  // равенство наоборот
  return !s21_is_equal(value_1, value_2);
}