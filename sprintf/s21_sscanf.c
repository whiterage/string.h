#include "../s21_string.h"

static const char *parse_format(const char *f, Format *tok);
static const char *s21_skip_spaces(const char *p);
static const char *s21_read_sign(const char *str, int *sign, int *remain);
static int s21_char_to_digit(int ch);
static const char *s21_sscanf_handle_c(const char *str, va_list *args,
                                       int *assigned, Format tok);
static const char *s21_sscanf_handle_percent(const char *str, int *assigned,
                                             Format tok);
static const char *s21_sscanf_handle_s(const char *str, va_list *args,
                                       int *assigned, Format tok);
static const char *s21_sscanf_handle_d(const char *str, va_list *args,
                                       int *assigned, Format tok);
static const char *s21_sscanf_handle_u(const char *str, va_list *args,
                                       int *assigned, Format tok);
static const char *s21_sscanf_handle_i(const char *str, va_list *args,
                                       int *assigned, Format tok);
static const char *s21_sscanf_handle_f(const char *str, va_list *args,
                                       int *assigned, Format tok);

static const char *parse_format(const char *f, Format *tok) {
  tok->width = 0;
  tok->suppress = 0;

  if (*f == '*') {
    tok->suppress = 1;
    f++;
  }
  while (*f >= '0' && *f <= '9') {
    tok->width = tok->width * 10 + (*f - '0');
    f++;
  }
  tok->spec = *f;
  if (*f) f++;
  return f;
}

static const char *s21_skip_spaces(const char *p) {
  while (p && *p && isspace((unsigned char)*p)) p++;
  return p;
}

static const char *s21_read_sign(const char *str, int *sign, int *remain) {
  *sign = 1;
  if (*remain > 0 && *str == '+') {
    str++;
    (*remain)--;
  } else if (*remain > 0 && *str == '-') {
    *sign = -1;
    str++;
    (*remain)--;
  }
  return str;
}

static int s21_char_to_digit(int ch) {
  if ('0' <= ch && ch <= '9') return ch - '0';
  if ('a' <= ch && ch <= 'f') return 10 + (ch - 'a');
  if ('A' <= ch && ch <= 'F') return 10 + (ch - 'A');
  return -1;
}

static const char *s21_sscanf_handle_c(const char *str, va_list *args,
                                       int *assigned, Format tok) {
  if (!*str) return NULL;
  int remain = tok.width > 0 ? tok.width : 1;

  char *out = tok.suppress ? NULL : va_arg(*args, char *);
  int count = 0;
  while (*str && remain > 0) {
    if (out) {
      *out++ = *str;
    }
    str++;
    remain--;
    count++;
  }
  if (count == 0) return NULL;

  if (!tok.suppress) (*assigned)++;
  return str;
}

static const char *s21_sscanf_handle_percent(const char *str, int *assigned,
                                             Format tok) {
  (void)assigned;
  (void)tok;
  if (*str == '%') return str + 1;
  return NULL;
}

static const char *s21_sscanf_handle_s(const char *str, va_list *args,
                                       int *assigned, Format tok) {
  str = s21_skip_spaces(str);
  if (!*str) return NULL;

  int remain = tok.width > 0 ? tok.width : INT_MAX;
  char *out = tok.suppress ? NULL : va_arg(*args, char *);
  int count = 0;

  while (*str && !isspace((unsigned char)*str) && remain > 0) {
    if (out) *out++ = *str;
    str++;
    remain--;
    count++;
  }
  if (out) *out = '\0';
  if (count == 0) return NULL;
  if (!tok.suppress) (*assigned)++;
  return str;
}

static const char *s21_sscanf_handle_d(const char *str, va_list *args,
                                       int *assigned, Format tok) {
  str = s21_skip_spaces(str);
  int remain = tok.width > 0 ? tok.width : INT_MAX;

  int sign = 1;
  str = s21_read_sign(str, &sign, &remain);

  long long val = 0;
  int digits = 0;
  while (*str && remain > 0) {
    int d = s21_char_to_digit((unsigned char)*str);
    if (d < 0 || d >= 10) break;
    val = val * 10 + d;
    digits++;
    str++;
    remain--;
  }
  if (digits == 0) return NULL;

  if (!tok.suppress) {
    int *out = va_arg(*args, int *);
    *out = (int)(sign * val);
    (*assigned)++;
  }
  return str;
}

static const char *s21_sscanf_handle_u(const char *str, va_list *args,
                                       int *assigned, Format tok) {
  str = s21_skip_spaces(str);
  int remain = tok.width > 0 ? tok.width : INT_MAX;

  int sign = 1;
  str = s21_read_sign(str, &sign, &remain);

  unsigned long long val = 0;
  int digits = 0;
  while (*str && remain > 0) {
    int d = s21_char_to_digit((unsigned char)*str);
    if (d < 0 || d >= 10) break;
    val = val * 10 + (unsigned)d;
    digits++;
    str++;
    remain--;
  }
  if (digits == 0) return NULL;

  if (!tok.suppress) {
    unsigned int *out = va_arg(*args, unsigned int *);
    unsigned int v = (unsigned int)val;
    if (sign < 0) v = (unsigned int)(-((long long)v));
    *out = v;
    (*assigned)++;
  }
  return str;
}

static const char *s21_sscanf_handle_i(const char *str, va_list *args,
                                       int *assigned, Format tok) {
  str = s21_skip_spaces(str);
  int remain = tok.width > 0 ? tok.width : INT_MAX;

  int sign = 1;
  str = s21_read_sign(str, &sign, &remain);

  int base = 10;

  if (remain > 0 && *str == '0') {
    const char *p = str;
    if (remain > 1 && *(p + 1) && (*(p + 1) == 'x' || *(p + 1) == 'X')) {
      base = 16;
      p += 2;
      remain -= 2;
      str = p;
    } else {
      base = 8;
      p += 1;
      remain -= 1;
      str = p;
    }
  }

  long long val = 0;
  int digits = 0;
  while (*str && remain > 0) {
    int d = s21_char_to_digit((unsigned char)*str);
    if (d < 0 || d >= base) break;
    val = val * base + d;
    digits++;
    str++;
    remain--;
  }
  if (digits == 0) return NULL;

  if (!tok.suppress) {
    int *out = va_arg(*args, int *);
    *out = (int)(sign * val);
    (*assigned)++;
  }
  return str;
}

static const char *s21_sscanf_handle_f(const char *str, va_list *args,
                                       int *assigned, Format tok) {
  str = s21_skip_spaces(str);
  int remain = tok.width > 0 ? tok.width : INT_MAX;

  int sign = 1;
  str = s21_read_sign(str, &sign, &remain);

  int any_digits = 0;
  long double val = 0.0L;

  // целая часть
  while (*str && remain > 0) {
    int d = s21_char_to_digit((unsigned char)*str);
    if (d < 0 || d > 9) break;
    val = val * 10.0L + d;
    any_digits = 1;
    str++;
    remain--;
  }

  // дробная часть
  if (remain > 0 && *str == '.') {
    str++;
    remain--;
    long double frac = 0.0L, base = 0.1L;
    while (*str && remain > 0) {
      int d = s21_char_to_digit((unsigned char)*str);
      if (d < 0 || d > 9) break;
      frac += d * base;
      base *= 0.1L;
      any_digits = 1;
      str++;
      remain--;
    }
    val += frac;
  }

  // экспонента
  if (remain > 0 && (*str == 'e' || *str == 'E')) {
    const char *save = str;
    int save_rem = remain;

    str++;
    remain--;
    int exp_sign = 1;
    str = s21_read_sign(str, &exp_sign, &remain);

    int exp_val = 0, exp_digits = 0;
    while (*str && remain > 0) {
      int d = s21_char_to_digit((unsigned char)*str);
      if (d < 0 || d > 9) break;
      exp_val = exp_val * 10 + d;
      exp_digits++;
      str++;
      remain--;
    }
    if (exp_digits == 0) {
      str = save;
      remain = save_rem;
    } else {
      long double pow10 = 1.0L;
      for (int i = 0; i < exp_val; i++) pow10 *= 10.0L;
      if (exp_sign < 0)
        val /= pow10;
      else
        val *= pow10;
    }
  }

  if (!any_digits) return NULL;

  if (!tok.suppress) {
    float *out = va_arg(*args, float *);  // <-- ВАЖНО: %f пишет в float*
    *out = (float)(sign * val);
    (*assigned)++;
  }
  return str;
}

int s21_sscanf(const char *str, const char *format, ...) {
  if (!str || !format) return 0;

  va_list args;
  va_start(args, format);
  int assigned = 0;

  for (const char *f = format; *f;) {
    if (*f == '%') {
      f++;
      if (*f == '\0') break;

      Format tok;
      f = parse_format(f, &tok);

      switch (tok.spec) {
        case 'c':
          str = s21_sscanf_handle_c(str, &args, &assigned, tok);
          break;
        case 's':
          str = s21_sscanf_handle_s(str, &args, &assigned, tok);
          break;
        case '%':
          str = s21_sscanf_handle_percent(str, &assigned, tok);
          break;
        case 'd':
          str = s21_sscanf_handle_d(str, &args, &assigned, tok);
          break;
        case 'i':
          str = s21_sscanf_handle_i(str, &args, &assigned, tok);
          break;
        case 'u':
          str = s21_sscanf_handle_u(str, &args, &assigned, tok);
          break;
        case 'f':
          str = s21_sscanf_handle_f(str, &args, &assigned, tok);
          break;
        default:
          str = NULL;
          break;
      }
      if (!str) break;

    } else if (isspace((unsigned char)*f)) {
      str = s21_skip_spaces(str);
      f++;

    } else {
      if (!*str || *str != *f) {
        str = NULL;
        break;
      }
      str++;
      f++;
    }
  }

  va_end(args);
  return assigned;
}