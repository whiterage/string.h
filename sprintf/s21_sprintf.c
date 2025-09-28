#include <stdarg.h>
#include <wchar.h>

#include "../s21_string.h"

static void handle_percent(char *str, int *written, const FormatSpec *fs);
static void handle_char(char *str, int *written, const FormatSpec *fs,
                        va_list *ap);
static void handle_string(char *str, int *written, const FormatSpec *fs,
                          va_list *ap);
static void handle_signed(char *str, int *written, const FormatSpec *fs,
                          va_list *ap);
static void handle_unsigned(char *str, int *written, const FormatSpec *fs,
                            va_list *ap);
static void handle_floatf(char *str, int *written, const FormatSpec *fs,
                          va_list *ap);

int s21_sprintf(char *str, const char *format, ...) {
  va_list args;
  va_start(args, format);

  int written = 0;
  const char *p = format;

  while (*p) {
    if (*p != '%') {
      s21_buf_putc(str, &written, *p++);
      continue;
    }

    p++;
    FormatSpec fs;
    const char *after = s21_parse_format(p, &fs);

    if (fs.spec == '\0') {
      s21_buf_putc(str, &written, '%');
      p = (after == p && *after) ? after + 1 : after;
      continue;
    }

    switch (fs.spec) {
      case '%':
        handle_percent(str, &written, &fs);
        break;
      case 'c':
        handle_char(str, &written, &fs, &args);
        break;
      case 's':
        handle_string(str, &written, &fs, &args);
        break;
      case 'd':
      case 'i':
        handle_signed(str, &written, &fs, &args);
        break;
      case 'u':
        handle_unsigned(str, &written, &fs, &args);
        break;
      case 'f':
        handle_floatf(str, &written, &fs, &args);
        break;
    }
    p = after;
  }

  str[written] = '\0';
  va_end(args);
  return written;
}

static void handle_percent(char *str, int *written, const FormatSpec *fs) {
  int pad = (fs->width > 1) ? (fs->width - 1) : 0;
  if (!fs->flag_minus) s21_buf_putnchar(str, written, ' ', pad);
  s21_buf_putc(str, written, '%');
  if (fs->flag_minus) s21_buf_putnchar(str, written, ' ', pad);
}

static void handle_char(char *str, int *written, const FormatSpec *fs,
                        va_list *ap) {
  int ch;
  if (fs->length == 'l') {
    wint_t wc = va_arg(*ap, wint_t);
    ch = (int)(wc & 0xFF);
  } else {
    ch = va_arg(*ap, int);
  }

  int pad = (fs->width > 1) ? (fs->width - 1) : 0;
  if (!fs->flag_minus) s21_buf_putnchar(str, written, ' ', pad);
  s21_buf_putc(str, written, (char)ch);
  if (fs->flag_minus) s21_buf_putnchar(str, written, ' ', pad);
}

static void handle_string(char *str, int *written, const FormatSpec *fs,
                          va_list *ap) {
  int limit = (fs->precision >= 0) ? fs->precision : -1;
  const char *src = NULL;
  char tmp_ascii[1024];

  if (fs->length == 'l') {
    const wchar_t *ws = va_arg(*ap, const wchar_t *);
    if (!ws) {
      src = "(null)";
    } else {
      int i = 0;
      while (i < (int)sizeof(tmp_ascii) - 1 && ws[i]) {
        unsigned wc = (unsigned)ws[i++];
        tmp_ascii[i - 1] = (wc < 128U) ? (char)wc : '?';
      }
      tmp_ascii[i] = '\0';
      src = tmp_ascii;
    }
  } else {
    const char *s = va_arg(*ap, const char *);
    src = s ? s : "(null)";
  }

  int visible = 0;
  while (src[visible] && (limit < 0 || visible < limit)) visible++;
  int pad = (fs->width > visible) ? (fs->width - visible) : 0;

  if (!fs->flag_minus) s21_buf_putnchar(str, written, ' ', pad);
  s21_buf_puts_lim(str, written, src, limit);
  if (fs->flag_minus) s21_buf_putnchar(str, written, ' ', pad);
}

static void handle_signed(char *str, int *written, const FormatSpec *fs,
                          va_list *ap) {
  long long v;
  if (fs->length == 'l') {
    v = (long long)va_arg(*ap, long);
  } else if (fs->length == 'h') {
    v = (short)va_arg(*ap, int);
  } else {
    v = (int)va_arg(*ap, int);
  }

  char sign_char = 0;
  unsigned long long mag;
  if (v < 0) {
    sign_char = '-';
    mag = (unsigned long long)(-(v + 1)) + 1ULL;
  } else {
    mag = (unsigned long long)v;
    if (fs->flag_plus)
      sign_char = '+';
    else if (fs->flag_space)
      sign_char = ' ';
  }

  int min_digits = (fs->precision >= 0 ? fs->precision : 0);
  char core[128];
  int core_len = s21_build_int(core, mag, 10, min_digits, 0);
  if (mag == 0ULL && fs->precision == 0) core_len = 0;

  int sign_len = sign_char ? 1 : 0;
  int pad_spaces = (fs->width > sign_len + core_len)
                       ? (fs->width - (sign_len + core_len))
                       : 0;

  if (!fs->flag_minus) s21_buf_putnchar(str, written, ' ', pad_spaces);
  if (sign_char) s21_buf_putc(str, written, sign_char);
  for (int i = 0; i < core_len; i++) s21_buf_putc(str, written, core[i]);
  if (fs->flag_minus) s21_buf_putnchar(str, written, ' ', pad_spaces);
}

static void handle_unsigned(char *str, int *written, const FormatSpec *fs,
                            va_list *ap) {
  unsigned long long v;
  if (fs->length == 'l')
    v = (unsigned long)va_arg(*ap, unsigned long);
  else if (fs->length == 'h')
    v = (unsigned short)va_arg(*ap, unsigned int);
  else
    v = (unsigned int)va_arg(*ap, unsigned int);

  int min_digits = (fs->precision >= 0 ? fs->precision : 0);
  char core[128];
  int core_len = s21_build_int(core, v, 10, min_digits, 0);
  if (v == 0ULL && fs->precision == 0) core_len = 0;

  int pad_spaces = (fs->width > core_len) ? (fs->width - core_len) : 0;
  if (!fs->flag_minus) s21_buf_putnchar(str, written, ' ', pad_spaces);
  for (int i = 0; i < core_len; i++) s21_buf_putc(str, written, core[i]);
  if (fs->flag_minus) s21_buf_putnchar(str, written, ' ', pad_spaces);
}

static void handle_floatf(char *str, int *written, const FormatSpec *fs,
                          va_list *ap) {
  double v = va_arg(*ap, double);
  int prec = (fs->precision >= 0) ? fs->precision : 6;

  char core[128];
  int is_nan = 0, is_inf = 0, is_negzero = 0;
  int core_len = s21_build_float(core, (long double)v, prec, &is_nan, &is_inf,
                                 &is_negzero);

  char sign_char = 0;
  if (!is_nan && !is_inf) {
    int neg = (v < 0.0) || is_negzero;
    if (neg)
      sign_char = '-';
    else if (fs->flag_plus)
      sign_char = '+';
    else if (fs->flag_space)
      sign_char = ' ';
  }

  int visible = core_len + (sign_char ? 1 : 0);
  int pad = (fs->width > visible) ? (fs->width - visible) : 0;

  if (!fs->flag_minus) s21_buf_putnchar(str, written, ' ', pad);
  if (sign_char) s21_buf_putc(str, written, sign_char);
  for (int i = 0; i < core_len; i++) s21_buf_putc(str, written, core[i]);
  if (fs->flag_minus) s21_buf_putnchar(str, written, ' ', pad);
}