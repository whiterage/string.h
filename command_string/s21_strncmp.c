#include "../s21_string.h"

int s21_strncmp(const char *str1, const char *str2, size_t n) {
  unsigned int i = 0;
  int flag = 0;

  if (n == 0) {
    flag = 0;
  }

  while (i < n && flag == 0 && *(str1 + i) != '\0' && *(str2 + i) != '\0') {
    flag = *(str1 + i) - *(str2 + i);
    i++;
  }

  if (i < n && flag == 0) {
    flag = *(str1 + i) - *(str2 + i);
  }

  return flag;
}