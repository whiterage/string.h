#include "../s21_string.h"

char *s21_strchr(const char *str, int c) {
  unsigned int i = 0;
  int flag = 1;
  void *s;

  while (str[i] != '\0' && flag == 1) {
    if ((str[i]) == (char)c) {
      flag = 0;
    } else
      i++;
  }
  if (flag == 1 && (char)c != '\0') {
    s = NULL;
  } else {
    s = (char *)(str + i);
  }

  return s;
}