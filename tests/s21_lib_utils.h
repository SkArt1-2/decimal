
#ifndef S21_DECIMAL_H_UTILS
#define S21_DECIMAL_H_UTILS

#define S21_INT_MAX ((int)((1U << (sizeof(int) * 8 - 1)) - 1))
#define S21_INT_MIN (-S21_INT_MAX - 1)

#define S21_MAX_UINT 4294967295U
#define S21_OK 0
#define S21_INF 1
#define S21_NEG_INF 2
#define S21_NAN 3

#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "s21_decimal.h"

/*
* Вычисляет степень числа

* @param src указатель на число decimal
* @returns число степени от 0 до 28
*/
unsigned int s21_get_scale(s21_decimal* src);
/*
* Устанавливает степень числа

* @param src указатель на число decimal
* @param scale степень для устанвки
* @return 0 в случае успеха, 1 - в случае ошибки
*/
int s21_set_scale(s21_decimal* src, int scale);
/*
* Вычисляет знак числа

* @param src указатель на число decimal
* @returns Знак числа (0 - положительное, 1 - отрицательное)
*/
unsigned int s21_get_sign(s21_decimal* src);
/*
* Устанавливает знак числа

* @param src указатель на число decimal
* @param sign знак числа (0 - положительное, 1 - отрицательное)
* @return 0 в случае успеха, 1 - в случае ошибки
*/
int s21_set_sign(s21_decimal* src, int sign);
/*
* Обнуляет указанный decimal

* @param src указатель на число decimal
*/
void s21_reset(s21_decimal* src);
int s21_is_zero(s21_decimal d);
int s21_validate_decimal(s21_decimal num);

/*
* Складывает decimal с интовым числом

* @param value указатель на число, которое делим
* @param devisor число которое прибавляем
*/
void s21_sum_with_uint(s21_decimal* value, unsigned int digit);
/*
* Делит decimal на интовый делитель

* @param value указатель на число, которое делим
* @param devisor число на которое делим
*/
void s21_divide_by_uint(s21_decimal* value, unsigned int devisor);
int s21_multiply_96(s21_decimal* value, unsigned int multiplier);
int s21_multiply_128(unsigned int* bits, unsigned int multiplier);
int s21_multiply_nbit(unsigned int* bits, unsigned int multiplier,
                      int arr_size);
int s21_mul_by_10(s21_decimal* d);
void s21_normalize(s21_decimal* value_1, s21_decimal* value_2);
unsigned int s21_power_uint(unsigned int src, unsigned int exp);
int s21_div_calc_fractional(s21_decimal* result, s21_decimal* remainder,
                            s21_decimal value_2, int* scale);
void s21_apply_bankers_rounding(s21_decimal* result, s21_decimal remainder,
                                s21_decimal value_2);
int s21_mul_by_10_local(s21_decimal* d);
int s21_div_integer(s21_decimal value_1, s21_decimal value_2,
                    s21_decimal* result, s21_decimal* remainder);

void s21_move_96bits_left(unsigned int* bits);
void s21_move_96bits_right(unsigned int* bits, int offset);
void s21_move_128bits_left(unsigned int* bits);
void s21_move_128bits_right(unsigned int* bits, int offset);
void s21_move_bits_left(unsigned int* bits, int arr_size);
void s21_move_bits_right(unsigned int* bits, int arr_size, int offset);
int s21_shift_left(s21_decimal* d, int shift);
int s21_get_bit(s21_decimal d, int index);
void s21_set_bit(s21_decimal* d, int index, int value);

/*
* Выводит мантиссу s21_decimal в консоль

* @param ptr указатель на s21_decimal
*/
void s21_print_decimal(s21_decimal* ptr);
void s21_print_96bits(const unsigned int* ptr);
void s21_print_int(unsigned int num);

int s21_validate_float_range(float src);
void s21_format_float_to_string(float src, char* buffer, int buf_size);
long double s21_parse_mantissa_from_string(const char* sci_str, int* scale);
int s21_parse_exponent_from_string(const char* sci_str);
long double s21_adjust_mantissa_for_scale(int* scale, long double mantissa);

int s21_is_greater_mantissa(s21_decimal value_1, s21_decimal value_2);
int s21_add_mantissa(s21_decimal value_1, s21_decimal value_2,
                     s21_decimal* result);
int s21_sub_mantissa(s21_decimal value_1, s21_decimal value_2,
                     s21_decimal* result);

void s21_convert_mantissa_to_bits(long double mantissa, s21_decimal* dst);
double s21_convert_bits_to_double(s21_decimal src);
double s21_apply_scale_to_value(double value, int scale);

#endif