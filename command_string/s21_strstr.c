#include "../s21_string.h"

char *s21_strstr(const char *haystack, const char *needle) {
  // Проверка на пустой needle
  if (*needle == '\0') {
    return (char *)haystack;
  }

  s21_size_t haystack_len = s21_strlen(haystack);
  s21_size_t needle_len = s21_strlen(needle);

  for (s21_size_t i = 0; i <= haystack_len - needle_len; i++) {
    // Проверка первого символа
    if (needle[0] == haystack[i]) {
      // Проверка остальных символов
      s21_size_t j;
      for (j = 1; j < needle_len; j++) {
        if (haystack[i + j] != needle[j]) {
          break;
        }
      }
      // Если прошли весь needle без break
      if (j == needle_len) {
        return (char *)haystack + i;
      }
    }
  }
  return NULL;
}