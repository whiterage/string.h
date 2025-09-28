#include "../s21_string.h"
char *s21_strpbrk(const char *str1, const char *str2) {
  // Проверка на NULL указатели
  if (str1 == NULL || str2 == NULL) {
    return NULL;
  }

  s21_size_t len1 = s21_strlen(str1);
  s21_size_t len2 = s21_strlen(str2);

  // Перебираем символы в str1
  for (s21_size_t i = 0; i < len1; i++) {
    // Проверяем наличие символа в str2
    for (s21_size_t j = 0; j < len2; j++) {
      if (str1[i] == str2[j]) {
        return (char *)(str1 + i);  // Возвращаем указатель на str1
      }
    }
  }
  return NULL;
}