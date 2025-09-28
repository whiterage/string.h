#include "../s21_string.h"

void *s21_memset(void *str, int c, size_t n) {
  unsigned char *p = (unsigned char *)str;
  unsigned char ch = (unsigned char)c;

  for (size_t i = 0; i < n; i++) p[i] = ch;
  return str;
}