#include "../s21_string.h"
#include "s21_errors.h"

char *s21_strerror(int errnum) {
  static char result[1024] = {'\0'};

  if (errnum <= MIN_ERROR_NUMBER || errnum >= MAX_ERROR_NUMBER) {
    sprintf(result, "%s%d", UNKNOWN_ERROR, errnum);
  } else {
    s21_strncpy(result, error_arr[errnum], sizeof(result) - 1);
    result[sizeof(result) - 1] = '\0';
  }

  return result;
}