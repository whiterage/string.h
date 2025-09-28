#include "../s21_string.h"

char *s21_strtok(char *str, const char *delim) {
  static char *save_ptr = NULL;

  if (str != NULL) {
    save_ptr = str;
  }

  char *ptr = (str == NULL) ? save_ptr : str;

  if (ptr == NULL) {
    return NULL;
  }

  while (*ptr != '\0') {
    int i;
    for (i = 0; delim[i] != '\0'; i++) {
      if (*ptr == delim[i]) {
        break;
      }
    }
    if (delim[i] == '\0') {
      break;
    }
    ptr++;
  }

  if (*ptr == '\0') {
    save_ptr = NULL;
    return NULL;
  }

  char *start = ptr;
  while (*ptr != '\0') {
    int i;
    for (i = 0; delim[i] != '\0'; i++) {
      if (*ptr == delim[i]) {
        break;
      }
    }
    if (delim[i] != '\0') {
      *ptr = '\0';
      save_ptr = ptr + 1;
      return start;
    }
    ptr++;
  }

  save_ptr = NULL;
  return start;
}