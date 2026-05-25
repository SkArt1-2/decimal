
#ifndef S21_DECIMAL_H_TESTS
#define S21_DECIMAL_H_TESTS

#include <check.h>
#include <stdio.h>

#include "../s21_decimal.h"
#include "../s21_lib_utils.h"

Suite* s21_convert_suite(void);
Suite* s21_other_suite(void);
Suite* s21_arithmetic_suite(void);
Suite* s21_compare_suite(void);
Suite* s21_lib_utils_suite(void);

#endif
