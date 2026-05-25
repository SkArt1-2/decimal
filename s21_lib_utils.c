
#include "s21_lib_utils.h"

// BASE DECIMAL UTILITIES
unsigned int s21_get_scale(s21_decimal* src) {
  if (src == NULL) return 0;
  return (src->bits[3] >> 16) & 0xFF;
}
int s21_set_scale(s21_decimal* src, int scale) {
  if (src == NULL) return 0;
  if (scale < 0 || scale > 28) return 1;

  src->bits[3] &= ~(0xFF << 16);
  src->bits[3] |= (scale << 16);

  return 0;
}
unsigned int s21_get_sign(s21_decimal* src) {
  if (src == NULL) return 0;
  return (src->bits[3] >> 31) & 1;
}
int s21_set_sign(s21_decimal* src, int sign) {
  if (src == NULL) return 1;
  if (sign != 0 && sign != 1) return 1;

  src->bits[3] &= ~(1u << 31);
  if (sign) {
    src->bits[3] |= (1u << 31);
  }

  return 0;
}
void s21_reset(s21_decimal* src) {
  for (int i = 0; i < 4; i++) src->bits[i] = 0;
}
int s21_is_zero(s21_decimal d) {
  return d.bits[0] == 0 && d.bits[1] == 0 && d.bits[2] == 0;
}
int s21_validate_decimal(s21_decimal num) {
  int flag = 1;

  if ((num.bits[3] & 0x0000FFFF) != 0) {
    flag = 0;
  }
  int exponent = (num.bits[3] >> 16) & 0xFF;
  if (exponent > 28) {
    flag = 0;
  }
  if ((num.bits[3] & 0x7F000000) != 0) {
    flag = 0;
  }
  return flag;
}

// ARITHMETIC OPERATIONS

void s21_sum_with_uint(s21_decimal* value, unsigned int digit) {
  unsigned long long sum = 0;
  unsigned int tmp = 0;

  for (int i = 0; i < 3; i++) {
    if (i == 0)
      sum = (unsigned long long)value->bits[i] + digit;
    else
      sum = (unsigned long long)value->bits[i] + tmp;
    value->bits[i] = (unsigned int)sum;
    tmp = (unsigned int)(sum >> 32);
  }
}
void s21_divide_by_uint(s21_decimal* value, unsigned int devisor) {
  unsigned int result[] = {0, 0, 0};
  unsigned int buffer = 0;

  for (int i = 2; i >= 0; i--) {
    if (value->bits[i] == 0) continue;
    for (int j = 31; j >= 0; j--) {
      s21_move_96bits_left(&result[0]);
      buffer = (buffer << 1);

      buffer |= (value->bits[i] >> j) & 1;

      if (buffer >= devisor) {
        result[0] |= 1;
        buffer -= devisor;
      }
    }
  }

  for (int i = 0; i < 3; i++) {
    value->bits[i] = result[i];
  }
}
int s21_multiply_96(s21_decimal* value, unsigned int multiplier) {
  return s21_multiply_nbit(&value->bits[0], multiplier, 3);
}
int s21_multiply_128(unsigned int* bits, unsigned int multiplier) {
  return s21_multiply_nbit(bits, multiplier, 4);
}
int s21_multiply_nbit(unsigned int* bits, unsigned int multiplier,
                      int arr_size) {
  int result = 0;
  unsigned long long tmp = 0;
  for (int i = 0; i < arr_size; i++) {
    unsigned long long mr = (unsigned long long)bits[i] * multiplier + tmp;
    bits[i] = (unsigned int)mr;
    tmp = (unsigned int)(mr >> 32);
  }
  if (tmp > 0) result = 1;
  return result;
}
int s21_mul_by_10(s21_decimal* d) {
  unsigned long long carry = 0;
  for (int i = 0; i < 3; i++) {
    unsigned long long temp = (unsigned long long)d->bits[i] * 10 + carry;
    d->bits[i] = (unsigned int)(temp & 0xFFFFFFFF);
    carry = temp >> 32;
  }
  return (carry > 0);
}
int s21_mul_by_10_local(s21_decimal* d) {
  s21_decimal temp = *d;
  int status = 0;
  if (s21_shift_left(d, 3) != S21_OK) status = 1;
  if (!status && s21_shift_left(&temp, 1) != S21_OK) status = 1;
  if (!status) status = s21_add_mantissa(*d, temp, d);
  return status;
}
void s21_normalize(s21_decimal* value_1, s21_decimal* value_2) {
  int s1 = s21_get_scale(value_1);
  int s2 = s21_get_scale(value_2);
  while (s1 != s2) {
    if (s1 < s2) {
      if (!s21_mul_by_10(value_1)) {
        s1++;
        s21_set_scale(value_1, s1);
      } else {
        break;
      }
    } else {
      if (!s21_mul_by_10(value_2)) {
        s2++;
        s21_set_scale(value_2, s2);
      } else {
        break;
      }
    }
  }
}
int s21_div_integer(s21_decimal value_1, s21_decimal value_2,
                    s21_decimal* result, s21_decimal* remainder) {
  s21_reset(result);
  s21_reset(remainder);

  if (s21_is_zero(value_2)) return S21_NAN;

  for (int i = 95; i >= 0; i--) {
    s21_shift_left(remainder, 1);
    s21_set_bit(remainder, 0, s21_get_bit(value_1, i));

    int cmp = s21_is_greater_mantissa(*remainder, value_2);
    if (cmp || !s21_is_greater_mantissa(value_2, *remainder)) {
      s21_sub_mantissa(*remainder, value_2, remainder);
      s21_set_bit(result, i, 1);
    }
  }
  return S21_OK;
}

int s21_div_calc_fractional(s21_decimal* result, s21_decimal* remainder,
                            s21_decimal value_2, int* scale) {
  int status = S21_OK;
  s21_decimal digit_res = {0};
  s21_decimal temp_rem = {0};

  while (!s21_is_zero(*remainder) && *scale < 28) {
    s21_decimal next_res = *result;

    if (s21_mul_by_10_local(&next_res)) break;
    if (s21_mul_by_10_local(remainder)) break;

    s21_div_integer(*remainder, value_2, &digit_res, &temp_rem);
    *remainder = temp_rem;

    if (s21_add_mantissa(next_res, digit_res, result)) break;

    (*scale)++;
  }
  return status;
}
void s21_apply_bankers_rounding(s21_decimal* result, s21_decimal remainder,
                                s21_decimal value_2) {
  s21_decimal rem_x2 = remainder;
  int flow = s21_add_mantissa(remainder, remainder, &rem_x2);

  int cmp = -1;
  if (flow) {
    cmp = 1;
  } else {
    if (s21_is_greater_mantissa(rem_x2, value_2))
      cmp = 1;
    else if (!s21_is_greater_mantissa(value_2, rem_x2))
      cmp = 0;
    else
      cmp = -1;
  }

  int add_one = 0;
  if (cmp == 1) {
    add_one = 1;
  } else if (cmp == 0) {
    int last_bit = s21_get_bit(*result, 0);
    if (last_bit) add_one = 1;
  }

  if (add_one) {
    s21_decimal one = {{1, 0, 0, 0}};
    s21_add_mantissa(*result, one, result);
  }
}

unsigned int s21_power_uint(unsigned int src, unsigned int exp) {
  if (exp == 0) return 1;

  unsigned int result = 1;
  for (unsigned int i = 0; i < exp; i++) {
    result *= src;
  }
  return result;
}

// DECIMAL MEMORY UTILITIES

void s21_move_96bits_left(unsigned int* bits) { s21_move_bits_left(bits, 3); }
void s21_move_96bits_right(unsigned int* bits, int offset) {
  s21_move_bits_right(bits, 3, offset);
}
void s21_move_128bits_left(unsigned int* bits) { s21_move_bits_left(bits, 4); }
void s21_move_128bits_right(unsigned int* bits, int offset) {
  s21_move_bits_right(bits, 4, offset);
}
void s21_move_bits_left(unsigned int* bits, int arr_size) {
  unsigned int save = 0;
  for (int i = 0; i < arr_size; i++) {
    unsigned int tmp = (bits[i] >> 31) & 1;
    bits[i] = (bits[i] << 1) | save;
    save = tmp;
  }
}
void s21_move_bits_right(unsigned int* bits, int arr_size, int offset) {
  unsigned int save = 0;
  unsigned int mask = (1 << offset) - 1;
  for (int i = arr_size - 1; i >= 0; i--) {
    unsigned int tmp = bits[i] & mask;
    bits[i] = (bits[i] >> offset) | (save << (32 - offset));
    save = tmp;
  }
}
int s21_shift_left(s21_decimal* d, int shift) {
  int res = S21_OK;
  for (int k = 0; k < shift; k++) {
    int b1 = s21_get_bit(*d, 31);
    int b2 = s21_get_bit(*d, 63);
    int b3 = s21_get_bit(*d, 95);
    if (b3) res = 1;
    d->bits[0] <<= 1;
    d->bits[1] <<= 1;
    d->bits[2] <<= 1;
    if (b1) s21_set_bit(d, 32, 1);
    if (b2) s21_set_bit(d, 64, 1);
  }
  return res;
}
int s21_get_bit(s21_decimal d, int index) {
  int mask = 1u << (index % 32);
  return (d.bits[index / 32] & mask) != 0;
}
void s21_set_bit(s21_decimal* d, int index, int value) {
  int mask = 1u << (index % 32);
  if (value)
    d->bits[index / 32] |= mask;
  else
    d->bits[index / 32] &= ~mask;
}

// DEBUG HELPERS

void s21_print_decimal(s21_decimal* ptr) {
  int sign = s21_get_sign(ptr);
  int scale = s21_get_scale(ptr);
  printf("printing decimal. sign: %d. scale %d\n", sign, scale);
  for (int i = 2; i >= 0; i--) {
    for (int j = 31; j >= 0; j--) {
      printf("%u", (ptr->bits[i] >> j) & 1);
    }
    printf(" ");
  }
  printf("\n");
}
void s21_print_96bits(const unsigned int* ptr) {
  for (int i = 2; i >= 0; i--) {
    for (int j = 31; j >= 0; j--) {
      printf("%u", (ptr[i] >> j) & 1);
    }
    printf(" ");
  }
  printf("\n");
}
void s21_print_int(unsigned int num) {
  for (int i = 31; i >= 0; i--) {
    printf("%u", (num >> i) & 1);
  }
  printf("\n");
}

// FLOAT VALIDATION

int s21_validate_float_range(float src) {
  int flag = 0;
  if (isnan(src) || isinf(src)) {
    flag = 1;
  }

  float abs_value = fabsf(src);
  if (abs_value == 0.0f)
    flag = 0;
  else if (abs_value < 1e-28f)
    flag = 1;
  else if (abs_value > 7.9228162514264337593543950335e28f)
    flag = 1;

  return flag;
}

// STRING FORMATTING AND PARSING

void s21_format_float_to_string(float src, char* buffer, int buf_size) {
  snprintf(buffer, buf_size, "%.6e", fabsf(src));
}
long double s21_parse_mantissa_from_string(const char* sci_str, int* scale) {
  char mantissa_part[50] = {0};
  const char* exp_position = strchr(sci_str, 'e');

  if (exp_position == NULL) {
    *scale = 0;
    return 0.0L;
  } else {
    int length = exp_position - sci_str;
    strncpy(mantissa_part, sci_str, length);
    mantissa_part[length] = '\0';

    char* dot_position = strchr(mantissa_part, '.');
    *scale = 0;

    if (dot_position != NULL) {
      *scale = strlen(dot_position + 1);
      memmove(dot_position, dot_position + 1, strlen(dot_position));
    }

    return strtold(mantissa_part, NULL);
  }
}
int s21_parse_exponent_from_string(const char* sci_str) {
  const char* exp_position = strchr(sci_str, 'e');
  if (exp_position == NULL) {
    return 0;
  }
  return atoi(exp_position + 1);
}

// MANTISSA MANIPULATION

static void remove_trailing_zeros(long double* mantissa, int* scale) {
  while (*mantissa > 0.0L && fmodl(*mantissa, 10.0L) == 0.0L) {
    *mantissa /= 10.0L;
    (*scale)--;
  }
}
long double s21_adjust_mantissa_for_scale(int* scale, long double mantissa) {
  remove_trailing_zeros(&mantissa, scale);

  while (*scale < 0 && mantissa != 0.0L) {
    mantissa *= 10.0L;
    (*scale)++;
  }

  while (*scale > 28) {
    mantissa /= 10.0L;
    (*scale)--;
  }

  if (*scale < 0) {
    *scale = 0;
  }

  return mantissa;
}

int s21_is_greater_mantissa(s21_decimal value_1, s21_decimal value_2) {
  int flag = 0;
  for (int i = 2; i >= 0 && flag == 0; i--) {
    if (value_1.bits[i] > value_2.bits[i]) flag = 2;
    if (value_1.bits[i] < value_2.bits[i]) flag = 1;
  }
  return flag - 1;
}
int s21_add_mantissa(s21_decimal value_1, s21_decimal value_2,
                     s21_decimal* result) {
  unsigned long long carry = 0;
  int overflow = 0;
  s21_reset(result);

  for (int i = 0; i < 3; i++) {
    unsigned long long sum = (unsigned long long)value_1.bits[i] +
                             (unsigned long long)value_2.bits[i] + carry;
    result->bits[i] = (unsigned int)(sum & 0xFFFFFFFF);
    carry = sum >> 32;
  }

  if (carry) overflow = 1;
  return overflow;
}

int s21_sub_mantissa(s21_decimal value_1, s21_decimal value_2,
                     s21_decimal* result) {
  s21_reset(result);
  unsigned long long borrow = 0;
  for (int i = 0; i < 3; i++) {
    unsigned long long a = value_1.bits[i];
    unsigned long long b = value_2.bits[i];
    if (a < b + borrow) {
      result->bits[i] = (unsigned int)((a + (1ULL << 32)) - b - borrow);
      borrow = 1;
    } else {
      result->bits[i] = (unsigned int)(a - b - borrow);
      borrow = 0;
    }
  }
  return 0;
}

// BIT CONVERSION OPERATIONS

void s21_convert_mantissa_to_bits(long double mantissa, s21_decimal* dst) {
  int bit_position = 0;

  while (mantissa >= 1.0L && bit_position < 96) {
    long double remainder = fmodl(mantissa, 2.0L);

    if (remainder >= 0.5L) {
      int word_index = bit_position / 32;
      int bit_index = bit_position % 32;
      dst->bits[word_index] |= (1u << bit_index);
    }

    mantissa = floorl(mantissa / 2.0L);
    bit_position++;
  }
}
double s21_convert_bits_to_double(s21_decimal src) {
  unsigned long long high_bits =
      ((unsigned long long)src.bits[2] << 32) | (unsigned long long)src.bits[1];
  unsigned long long low_bits = (unsigned long long)src.bits[0];

  double value = (double)high_bits * 4294967296.0 + (double)low_bits;

  return value;
}
double s21_apply_scale_to_value(double value, int scale) {
  if (scale > 0) {
    double divisor = pow(10.0, scale);
    value /= divisor;
  }
  return value;
}