#include <ctype.h>

#include "../s21_string.h"

void *s21_to_upper(const char *str) {
  if (!str) return NULL;

  size_t len = s21_strlen(str);
  char *out = (char *)malloc(len + 1);
  if (!out) return NULL;

  for (size_t i = 0; i < len; i++) {
    unsigned char ch = (unsigned char)str[i];
    out[i] = (char)toupper(ch);
  }
  out[len] = '\0';
  return out;
}

void *s21_to_lower(const char *str) {
  if (!str) return NULL;

  size_t len = s21_strlen(str);
  char *out = (char *)malloc(len + 1);
  if (!out) return NULL;

  for (size_t i = 0; i < len; i++) {
    unsigned char ch = (unsigned char)str[i];
    out[i] = (char)tolower(ch);
  }
  out[len] = '\0';
  return out;
}

void *s21_insert(const char *src, const char *str, size_t start_index) {
  if (!src || !str) return NULL;
  size_t ls = s21_strlen(src), li = s21_strlen(str);
  if (start_index > ls) return NULL;

  char *out = (char *)malloc(ls + li + 1);
  if (!out) return NULL;

  s21_memcpy(out, src, start_index);
  s21_memcpy(out + start_index, str, li);
  s21_memcpy(out + start_index + li, src + start_index, ls - start_index);

  out[ls + li] = '\0';
  return out;
}

void *s21_trim(const char *src, const char *trim_chars) {
  if (!src) return NULL;
  const char *tc = trim_chars ? trim_chars : " \t\n\r\v\f";
  unsigned char present[256] = {0};
  for (const unsigned char *p = (const unsigned char *)tc; *p; ++p)
    present[*p] = 1;

  size_t n = s21_strlen(src);
  size_t beg = 0, end = (n ? n - 1 : 0);

  while (beg < n && present[(unsigned char)src[beg]]) beg++;

  if (beg == n) {
    char *out = (char *)malloc(1);
    if (!out) return NULL;
    out[0] = '\0';
    return out;
  }

  while (present[(unsigned char)src[end]]) end--;

  size_t m = end - beg + 1;
  char *out = (char *)malloc(m + 1);
  if (!out) return NULL;

  s21_memcpy(out, src + beg, m);

  out[m] = '\0';
  return out;
}