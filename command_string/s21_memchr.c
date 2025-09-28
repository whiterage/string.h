#include "../s21_string.h"

void *s21_memchr(const void *str, int c, size_t n) {
  const unsigned char *p = (const unsigned char *)str;
  unsigned char ch = (unsigned char)c;

  for (size_t i = 0; i < n; i++) {
    if (p[i] == ch) return (void *)(p + i);
  }
  return NULL;
}