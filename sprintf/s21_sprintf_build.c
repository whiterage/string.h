#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#include "../s21_string.h"

int s21_build_int(char *dst, unsigned long long val, int base, int precision,
                  int uppercase) {
  int len_rev = 0;
  char rev[64];

  if (val == 0) {
    rev[len_rev++] = '0';
  } else {
    while (val > 0) {
      int d = val % base;
      rev[len_rev++] =
          (d < 10) ? ('0' + d) : (uppercase ? ('A' + d - 10) : ('a' + d - 10));
      val /= base;
    }
  }

  int zeros = (precision > len_rev) ? (precision - len_rev) : 0;

  for (int j = 0; j < zeros; j++) {
    dst[j] = '0';
  }

  for (int i = len_rev - 1; i >= 0; i--) {
    dst[zeros + (len_rev - 1 - i)] = rev[i];
  }

  return zeros + len_rev;
}

int s21_build_float(char *dst, long double v, int precision, int *is_nan,
                    int *is_inf, int *is_negzero) {
  int pos = 0;
  *is_nan = *is_inf = *is_negzero = 0;

  if (isnan((double)v)) {
    *is_nan = 1;
    dst[0] = 'n';
    dst[1] = 'a';
    dst[2] = 'n';
    return 3;
  }
  if (isinf((double)v)) {
    *is_inf = 1;
    dst[0] = 'i';
    dst[1] = 'n';
    dst[2] = 'f';
    return 3;
  }

  if (v == 0.0L) {
    long double inv = 1.0L / v;
    if (inv < 0.0L) *is_negzero = 1;
    v = 0.0L;
  }

  if (precision < 0) precision = 6;
  if (precision > 18) precision = 18;

  if (v < 0.0L) v = -v;

  unsigned long long scale = 1ULL;
  for (int i = 0; i < precision; ++i) scale *= 10ULL;

  const long double EPS = 1e-18L;
  unsigned long long rounded =
      (unsigned long long)floorl(v * (long double)scale + 0.5L + EPS);

  unsigned long long int_part =
      (precision > 0) ? (rounded / scale) : (unsigned long long)floorl(v + EPS);
  unsigned long long frac_raw = (precision > 0) ? (rounded % scale) : 0ULL;

  char tmp[64];
  int int_len = 0;
  if (int_part == 0ULL) {
    tmp[int_len++] = '0';
  } else {
    while (int_part > 0ULL) {
      tmp[int_len++] = (char)('0' + (int)(int_part % 10ULL));
      int_part /= 10ULL;
    }
    for (int i = 0; i < int_len / 2; ++i) {
      char c = tmp[i];
      tmp[i] = tmp[int_len - 1 - i];
      tmp[int_len - 1 - i] = c;
    }
  }
  for (int i = 0; i < int_len; ++i) dst[pos++] = tmp[i];

  if (precision > 0) {
    dst[pos++] = '.';
    unsigned long long div = scale / 10ULL;
    for (int i = 0; i < precision; ++i) {
      unsigned digit = (unsigned)((frac_raw / (div ? div : 1ULL)) % 10ULL);
      dst[pos++] = (char)('0' + digit);
      if (div) div /= 10ULL;
    }
  }

  return pos;
}