#include "../s21_string.h"

const char* s21_parse_format(const char* f, FormatSpec* out) {
  out->flag_minus = out->flag_plus = out->flag_space = 0;
  out->width = out->precision = -1;
  out->length = '\0';
  out->spec = '\0';

  if (!f || !*f) return f;

  while (*f == '-' || *f == '+' || *f == ' ') {
    if (*f == '-')
      out->flag_minus = 1;
    else if (*f == '+')
      out->flag_plus = 1;
    else if (*f == ' ')
      out->flag_space = 1;
    f++;
  }

  if (*f >= '0' && *f <= '9') {
    int w = 0;
    while (*f >= '0' && *f <= '9') {
      w = w * 10 + (*f - '0');
      f++;
    }
    out->width = w;
  }

  if (*f == '.') {
    f++;
    int p = 0, have = 0;
    while (*f >= '0' && *f <= '9') {
      p = p * 10 + (*f - '0');
      f++;
      have = 1;
    }
    out->precision = have ? p : 0;
  }
  if (*f == 'h' || *f == 'l') {
    out->length = *f;
    f++;
  }

  if (*f == 'c' || *f == 'd' || *f == 'i' || *f == 'u' || *f == 'f' ||
      *f == 's' || *f == '%') {
    out->spec = *f;
    f++;
  } else {
    out->spec = '\0';
  }

  return f;
}
