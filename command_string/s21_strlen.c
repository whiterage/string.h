#include "../s21_string.h"

s21_size_t s21_strlen(const char *str) {
  s21_size_t len_count_str = 0;
  while (str[len_count_str] != '\0') {
    len_count_str++;
  }
  return len_count_str;
}