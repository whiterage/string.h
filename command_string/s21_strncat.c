#include "../s21_string.h"

char *s21_strncat(char *dest, const char *src, size_t n) {
  if (!dest || !src) return dest;

  size_t i = 0;
  while (dest[i] != '\0') i++;

  size_t j = 0;
  while (j < n && src[j] != '\0') {
    dest[i + j] = src[j];
    j++;
  }
  dest[i + j] = '\0';
  return dest;
}