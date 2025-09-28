#include "../s21_string.h"

s21_size_t s21_strcspn(const char *str1, const char *str2) {
  for (s21_size_t i = 0; str1[i] != '\0'; i++) {
    for (s21_size_t j = 0; str2[j] != '\0'; j++) {
      if (str1[i] == str2[j]) {
        return i;
      }
    }
  }

  return s21_strlen(str1);
}