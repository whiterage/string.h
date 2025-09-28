#include "../s21_string.h"

char *s21_strrchr(const char *str, int c) {
  // Проверка на NULL указатель
  if (str == NULL) {
    return NULL;
  }

  // Проверка на пустую строку
  if (s21_strlen(str) == 0) {
    return NULL;
  }

  char new_c = (char)c;
  s21_size_t length = s21_strlen(str);

  // Начинаем с последнего символа
  for (s21_size_t i = length - 1;; i--) {
    // Проверка границ
    if (i >= length) {
      return NULL;
    }
    if (str[i] == new_c) {
      return (char *)(str + i);
    }
  }

  return NULL;
}