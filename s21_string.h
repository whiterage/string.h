#ifndef S21_STRING_H
#define S21_STRING_H

typedef unsigned long s21_size_t;
#define S21_NULL ((void *)0)

#include <ctype.h>
#include <limits.h>
#include <math.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct {
  int flag_minus, flag_plus, flag_space;
  int width, precision;
  char length;
  char spec;
} FormatSpec;

typedef struct {
  int width;
  int suppress;
  char spec;
} Format;

// 1-3
void *s21_memchr(const void *str, int c, s21_size_t n);
int s21_memcmp(const void *str1, const void *str2, s21_size_t n);
void *s21_memcpy(void *dest, const void *src, s21_size_t n);

// 4-6
void *s21_memset(void *str, int c, s21_size_t n);
char *s21_strncat(char *dest, const char *src, s21_size_t n);
char *s21_strchr(const char *str, int c);

// 7-9
int s21_strncmp(const char *str1, const char *str2, s21_size_t n);
char *s21_strncpy(char *dest, const char *src, s21_size_t n);
s21_size_t s21_strcspn(const char *str1, const char *str2);

// 10-12
char *s21_strerror(int errnum);
s21_size_t s21_strlen(const char *str);
char *s21_strpbrk(const char *str1, const char *str2);

// 13-15
char *s21_strrchr(const char *str, int c);
char *s21_strstr(const char *haystack, const char *needle);
char *s21_strtok(char *str, const char *delim);

// sprintf
int s21_sprintf(char *str, const char *format, ...);
int s21_build_int(char *dst, unsigned long long val, int base, int precision,
                  int uppercase);
int s21_build_float(char *dst, long double v, int precision, int *is_nan,
                    int *is_inf, int *is_negzero);
int is_digit(char c);
const char *s21_parse_format(const char *f, FormatSpec *out);
int s21_buf_putc(char *dst, int *pos, char c);
int s21_buf_putnchar(char *dst, int *pos, char c, int count);
int s21_buf_puts_lim(char *dst, int *pos, const char *s, int limit);

// доп задание
void *s21_to_upper(const char *str);
void *s21_to_lower(const char *str);
void *s21_insert(const char *src, const char *str, size_t start_index);
void *s21_trim(const char *src, const char *trim_chars);

// sscanf
int s21_sscanf(const char *str, const char *format, ...);

#endif
