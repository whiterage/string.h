#include <check.h>
#include <limits.h>
#include <string.h>

#include "../s21_string.h"

#define CK_EQ_INT(a, b) \
  ck_assert_msg((a) == (b), "got=%d exp=%d", (int)(a), (int)(b))
#define CK_EQ_DBL(a, b, eps)                              \
  ck_assert_msg(((a) - (b) < (eps) && (b) - (a) < (eps)), \
                "got=%.15g exp=%.15g", (double)(a), (double)(b))

// s21_memchr
START_TEST(s21_memchr_test_1) {
  char str[] = "Hello, World!";
  s21_size_t len = sizeof(str) - 1;
  char chr = 'o';
  ck_assert_ptr_eq(s21_memchr(str, chr, len), memchr(str, chr, len));
}
END_TEST

START_TEST(s21_memchr_test_2) {
  char str[] = "testing string for my s21 function memchr";
  s21_size_t len = sizeof(str) - 1;
  char chr = 's';
  ck_assert_ptr_eq(s21_memchr(str, chr, len), memchr(str, chr, len));
}
END_TEST

START_TEST(s21_memchr_test_3) {
  char str[] = "hi students from school 21";
  s21_size_t len = sizeof(str) - 1;
  char chr = '1';
  ck_assert_ptr_eq(s21_memchr(str, chr, len), memchr(str, chr, len));
}
END_TEST

START_TEST(s21_memchr_test_4) {
  char str[] = "hello \n  \\n some new testing ";
  s21_size_t len = sizeof(str) - 1;
  char chr = '\n';
  ck_assert_ptr_eq(s21_memchr(str, chr, len), memchr(str, chr, len));
}
END_TEST

START_TEST(s21_memchr_test_5) {
  char str[] = "hello \n  \n some new testing ";
  s21_size_t len = sizeof(str) - 1;
  char chr = '\n';
  ck_assert_ptr_eq(s21_memchr(str, chr, len), memchr(str, chr, len));
}
END_TEST

START_TEST(s21_memchr_test_6) {
  char str[] = "hello \n  \n some new testing ";
  s21_size_t len = sizeof(str) - 1;
  char chr = '\n';
  ck_assert_ptr_eq(s21_memchr(str, chr, len), memchr(str, chr, len));
}
END_TEST

START_TEST(s21_memchr_test_7) {
  char str[] = "hello \n  \\n some new testing ";
  s21_size_t len = sizeof(str) - 1;
  char chr = '-';
  ck_assert_ptr_eq(s21_memchr(str, chr, len), memchr(str, chr, len));
}
END_TEST

// s21_memcpm
START_TEST(s21_memcmp_test_1) {
  const char str1[] = "Hello, World!";
  const char str2[] = "Hello, World!";
  s21_size_t len = sizeof(str1) - 1;
  ck_assert_int_eq(s21_memcmp(str1, str2, len), memcmp(str1, str2, len));
}
END_TEST

START_TEST(s21_memcmp_test_2) {
  const char str1[] = "Hello, World!";
  const char str2[] = "Hello, world!";
  s21_size_t len = sizeof(str1) - 1;

  ck_assert_int_eq(s21_memcmp(str1, str2, len), memcmp(str1, str2, len));
}
END_TEST

START_TEST(s21_memcmp_test_3) {
  const char str1[] = "Hello, World!";
  const char str2[] = "Hello, world!";
  s21_size_t len = sizeof(str1) - 1;

  ck_assert_int_eq(s21_memcmp(str1, str2, len), memcmp(str1, str2, len));
}
END_TEST

START_TEST(s21_memcmp_test_4) {
  const char str1[] = " ";
  const char str2[] = "    ";
  s21_size_t len = sizeof(str1) - 1;

  ck_assert_int_eq(s21_memcmp(str1, str2, len), memcmp(str1, str2, len));
}
END_TEST

START_TEST(s21_memcmp_test_5) {
  const char str1[] = "   ";
  const char str2[] = "    ";
  s21_size_t len = sizeof(str1) - 1;

  ck_assert_int_eq(s21_memcmp(str1, str2, len), memcmp(str1, str2, len));
}
END_TEST

START_TEST(s21_memcmp_test_6) {
  const char str1[] = " \n";
  const char str2[] = " \n";
  s21_size_t len = sizeof(str1) - 1;

  ck_assert_int_eq(s21_memcmp(str1, str2, len), memcmp(str1, str2, len));
}
END_TEST

START_TEST(s21_memcmp_test_7) {
  const char str1[] = "hello";
  const char str2[] = "hello";
  s21_size_t len = sizeof(str1) - 1;

  ck_assert_int_eq(s21_memcmp(str1, str2, len), memcmp(str1, str2, len));
}
END_TEST

// s21_memcpy
START_TEST(s21_memcpy_test_1) {
  const char *src = "hello";
  s21_size_t len = s21_strlen(src) + 1;
  char s21_dest[1024] = {0};
  char dest[1024] = {0};

  s21_memcpy(s21_dest, src, len);
  memcpy(dest, src, len);

  ck_assert_str_eq(s21_dest, dest);
}
END_TEST

START_TEST(s21_memcpy_test_2) {
  const char *src = "   \n";
  s21_size_t len = s21_strlen(src) + 1;
  char s21_dest[1024] = {0};
  char dest[1024] = {0};

  s21_memcpy(s21_dest, src, len);
  memcpy(dest, src, len);

  ck_assert_str_eq(s21_dest, dest);
}
END_TEST

START_TEST(s21_memcpy_test_3) {
  const char *src = "hello";
  s21_size_t len = 0;
  char s21_dest[1024] = {0};
  char dest[1024] = {0};

  s21_memcpy(s21_dest, src, len);
  memcpy(dest, src, len);

  ck_assert_str_eq(s21_dest, dest);
}
END_TEST

START_TEST(s21_memcpy_test_4) {
  const char *src = "      ";
  s21_size_t len = 100;
  char s21_dest[1024] = {0};
  char dest[1024] = {0};

  s21_memcpy(s21_dest, src, len);
  memcpy(dest, src, len);

  ck_assert_str_eq(s21_dest, dest);
}
END_TEST

// s21_memset
START_TEST(s21_memset_test_1) {
  int c = 'c';
  s21_size_t len = 5;
  char s21_buffer[1024] = {0};
  char buffer[1024] = {0};

  s21_memset(s21_buffer, c, len);
  memset(buffer, c, len);

  ck_assert_mem_eq(s21_buffer, buffer, len);
}
END_TEST

START_TEST(s21_memset_test_2) {
  int c = ' ';
  s21_size_t len = 1024;
  char s21_buffer[1024] = {0};
  char buffer[1024] = {0};

  s21_memset(s21_buffer, c, len);
  memset(buffer, c, len);

  ck_assert_mem_eq(s21_buffer, buffer, len);
}
END_TEST

START_TEST(s21_memset_test_3) {
  int c = '4';
  s21_size_t len = 4;
  char s21_buffer[1024] = {0};
  char buffer[1024] = {0};

  s21_memset(s21_buffer, c, len);
  memset(buffer, c, len);

  ck_assert_mem_eq(s21_buffer, buffer, len);
}
END_TEST

START_TEST(s21_memset_test_4) {
  int c = 45;
  s21_size_t len = 0;
  char s21_buffer[1024] = {0};
  char buffer[1024] = {0};

  s21_memset(s21_buffer, c, len);
  memset(buffer, c, len);

  ck_assert_mem_eq(s21_buffer, buffer, len);
}
END_TEST

// s21_strncat
START_TEST(s21_strncat_test_1) {
  s21_size_t len = 5;
  char dest[1024] = "hello world";
  char s21_dest[1024] = "hello world";
  char src[1024] = "hello string";

  s21_strncat(s21_dest, src, len);
  strncat(dest, src, len);

  ck_assert_str_eq(s21_dest, dest);
}
END_TEST

START_TEST(s21_strncat_test_2) {
  s21_size_t len = 5;
  char dest[1024] = "";
  char s21_dest[1024] = "";
  char src[1024] = "hello string";

  s21_strncat(s21_dest, src, len);
  strncat(dest, src, len);

  ck_assert_str_eq(s21_dest, dest);
}
END_TEST
START_TEST(s21_strncat_test_3) {
  s21_size_t len = 5;
  char dest[1024] = "";
  char s21_dest[1024] = "";
  char src[1024] = "";

  s21_strncat(s21_dest, src, len);
  strncat(dest, src, len);

  ck_assert_str_eq(s21_dest, dest);
}
END_TEST

START_TEST(s21_strncat_test_4) {
  s21_size_t len = 4;
  char dest[1024] = "   ";
  char s21_dest[1024] = "   ";
  char src[1024] = "  ";

  s21_strncat(s21_dest, src, len);
  strncat(dest, src, len);

  ck_assert_str_eq(s21_dest, dest);
}
END_TEST

START_TEST(s21_strncat_test_5) {
  s21_size_t len = 10;
  char dest[1024] = "   end";
  char s21_dest[1024] = "   end";
  char src[1024] = "  ";

  s21_strncat(s21_dest, src, len);
  strncat(dest, src, len);

  ck_assert_str_eq(s21_dest, dest);
}
END_TEST

START_TEST(s21_strncat_test_6) {
  s21_size_t len = 1000;
  char dest[1024] = "   \nend";
  char s21_dest[1024] = "   \nend";
  char src[1024] = "\n";

  s21_strncat(s21_dest, src, len);
  strncat(dest, src, len);

  ck_assert_str_eq(s21_dest, dest);
}
END_TEST

START_TEST(s21_strncat_test_7) {
  s21_size_t len = 5;
  char dest[1024] = "end";
  char s21_dest[1024] = "end";
  char src[1024] = "            \n";

  s21_strncat(s21_dest, src, len);
  strncat(dest, src, len);

  ck_assert_str_eq(s21_dest, dest);
}
END_TEST

// s21_strchr
START_TEST(s21_strchr_test_1) {
  const char *str = "Hello, world!";
  char ch = ' ';

  void *s21_ptr = s21_strchr(str, ch);
  void *ptr = strchr(str, ch);

  ck_assert_ptr_eq(s21_ptr, ptr);
}
END_TEST

START_TEST(s21_strchr_test_2) {
  const char *str = "what is that    end";
  char ch = ' ';

  void *s21_ptr = s21_strchr(str, ch);
  void *ptr = strchr(str, ch);

  ck_assert_ptr_eq(s21_ptr, ptr);
}
END_TEST

START_TEST(s21_strchr_test_3) {
  const char *str = "base";
  char ch = 's';

  void *s21_ptr = s21_strchr(str, ch);
  void *ptr = strchr(str, ch);

  ck_assert_ptr_eq(s21_ptr, ptr);
}
END_TEST

START_TEST(s21_strchr_test_4) {
  const char *str = "some symb \n \n";
  char ch = '\n';

  void *s21_ptr = s21_strchr(str, ch);
  void *ptr = strchr(str, ch);

  ck_assert_ptr_eq(s21_ptr, ptr);
}
END_TEST

START_TEST(s21_strchr_test_5) {
  const char *str = "everything";
  char ch = 'L';

  void *s21_ptr = s21_strchr(str, ch);
  void *ptr = strchr(str, ch);

  ck_assert_ptr_eq(s21_ptr, ptr);
}
END_TEST

START_TEST(s21_strchr_test_6) {
  const char *str = "everything";
  char ch = ' ';

  void *s21_ptr = s21_strchr(str, ch);
  void *ptr = strchr(str, ch);

  ck_assert_ptr_eq(s21_ptr, ptr);
}
END_TEST

START_TEST(s21_strchr_test_7) {
  const char *str = "   everything";
  char ch = '\n';

  void *s21_ptr = s21_strchr(str, ch);
  void *ptr = strchr(str, ch);

  ck_assert_ptr_eq(s21_ptr, ptr);
}
END_TEST

// s21_strncmp
START_TEST(s21_strncmp_test_1) {
  const char *str1 = "test";
  const char *str2 = "test";
  size_t n = 1000;

  int s21_cmp = s21_strncmp(str1, str2, n);
  int cmp = strncmp(str1, str2, n);

  ck_assert_int_eq(s21_cmp, cmp);
}
END_TEST

START_TEST(s21_strncmp_test_2) {
  const char *str1 = " ";
  const char *str2 = " ";
  size_t n = 1000;

  int s21_cmp = s21_strncmp(str1, str2, n);
  int cmp = strncmp(str1, str2, n);

  ck_assert_int_eq(s21_cmp, cmp);
}
END_TEST

START_TEST(s21_strncmp_test_3) {
  const char *str1 = "  ";
  const char *str2 = " ";
  size_t n = 1000;

  int s21_cmp = s21_strncmp(str1, str2, n);
  int cmp = strncmp(str1, str2, n);

  ck_assert_int_eq(s21_cmp, cmp);
}
END_TEST

START_TEST(s21_strncmp_test_4) {
  const char *str1 = " \n";
  const char *str2 = " \n";
  size_t n = 1000;

  int s21_cmp = s21_strncmp(str1, str2, n);
  int cmp = strncmp(str1, str2, n);

  ck_assert_int_eq(s21_cmp, cmp);
}
END_TEST

START_TEST(s21_strncmp_test_5) {
  const char *str1 = " 1231   \n";
  const char *str2 = " 1231   \n";
  size_t n = 1000;

  int s21_cmp = s21_strncmp(str1, str2, n);
  int cmp = strncmp(str1, str2, n);

  ck_assert_int_eq(s21_cmp, cmp);
}
END_TEST

// s21_strncpy
START_TEST(s21_strncpy_test_1) {
  char s21_dest[10] = {0};
  char dest[10] = {0};
  const char *src = "hi world";

  s21_strncpy(s21_dest, src, 3);
  strncpy(dest, src, 3);

  ck_assert_str_eq(s21_dest, dest);
}
END_TEST

START_TEST(s21_strncpy_test_2) {
  char s21_dest[10] = "  ";
  char dest[10] = "  ";
  const char *src = "   world";

  s21_strncpy(s21_dest, src, 3);
  strncpy(dest, src, 3);

  ck_assert_str_eq(s21_dest, dest);
}
END_TEST

START_TEST(s21_strncpy_test_3) {
  char s21_dest[1024] = "  ";
  char dest[1024] = "  ";
  const char *src = "   world";

  s21_strncpy(s21_dest, src, 100);
  strncpy(dest, src, 100);

  ck_assert_str_eq(s21_dest, dest);
}
END_TEST

START_TEST(s21_strncpy_test_4) {
  char s21_dest[1024] = "  ";
  char dest[1024] = "hello world and students";
  const char *src = "   world";

  s21_strncpy(s21_dest, src, 100);
  strncpy(dest, src, 100);

  ck_assert_str_eq(s21_dest, dest);
}
END_TEST

START_TEST(s21_strncpy_test_5) {
  char s21_dest[1024] = "test  ";
  char dest[1024] = "hello world and students";
  const char *src = "   world";

  s21_strncpy(s21_dest, src, 40);
  strncpy(dest, src, 40);

  ck_assert_str_eq(s21_dest, dest);
}
END_TEST

// s21_strcspn
START_TEST(s21_strcspn_test_1) {
  const char *str1 = "test";
  const char *str2 = "before test test";

  s21_size_t s21_res = s21_strcspn(str1, str2);
  s21_size_t res = strcspn(str1, str2);

  ck_assert_int_eq(s21_res, res);
}
END_TEST

START_TEST(s21_strcspn_test_2) {
  const char *str1 = " ";
  const char *str2 = "    ";

  s21_size_t s21_res = s21_strcspn(str1, str2);
  s21_size_t res = strcspn(str1, str2);

  ck_assert_int_eq(s21_res, res);
}
END_TEST

START_TEST(s21_strcspn_test_3) {
  const char *str1 = " \n";
  const char *str2 = "  \n    ";

  s21_size_t s21_res = s21_strcspn(str1, str2);
  s21_size_t res = strcspn(str1, str2);

  ck_assert_int_eq(s21_res, res);
}
END_TEST

START_TEST(s21_strcspn_test_4) {
  const char *str1 = "! hello world";
  const char *str2 = "!   another words";

  s21_size_t s21_res = s21_strcspn(str1, str2);
  s21_size_t res = strcspn(str1, str2);

  ck_assert_int_eq(s21_res, res);
}
END_TEST

START_TEST(s21_strcspn_test_5) {
  const char *str1 = " hello world    !";
  const char *str2 = "   another words       ! test";

  s21_size_t s21_res = s21_strcspn(str1, str2);
  s21_size_t res = strcspn(str1, str2);

  ck_assert_int_eq(s21_res, res);
}
END_TEST

START_TEST(s21_strcspn_test_6) {
  // Тест на пустую строку в str1
  const char *str1 = "";
  const char *str2 = "abcdef";

  s21_size_t s21_res = s21_strcspn(str1, str2);
  s21_size_t res = strcspn(str1, str2);

  ck_assert_int_eq(s21_res, res);
}
END_TEST

START_TEST(s21_strcspn_test_7) {
  // Тест на отсутствие совпадений
  const char *str1 = "123456";
  const char *str2 = "abcdef";

  s21_size_t s21_res = s21_strcspn(str1, str2);
  s21_size_t res = strcspn(str1, str2);

  // В этом случае результат должен быть равен длине str1
  ck_assert_int_eq(s21_res, strlen(str1));
  ck_assert_int_eq(res, strlen(str1));
}
END_TEST

START_TEST(s21_strcspn_test_8) {
  // Тест на совпадение первого символа
  const char *str1 = "abcdef";
  const char *str2 = "a";

  s21_size_t s21_res = s21_strcspn(str1, str2);
  s21_size_t res = strcspn(str1, str2);

  ck_assert_int_eq(s21_res, res);
  ck_assert_int_eq(s21_res, 0);
}
END_TEST

// s21_strlen

START_TEST(s21_strlen_test_1) {
  char test_string[1024] = "hello world!";
  s21_size_t s21_strlen_res = s21_strlen(test_string);
  s21_size_t original_strlen_res = strlen(test_string);
  ck_assert_int_eq(s21_strlen_res, original_strlen_res);
}
END_TEST

START_TEST(s21_strlen_test_2) {
  char test_string[1024] = "  '\0'  hello ";
  s21_size_t s21_strlen_res = s21_strlen(test_string);
  s21_size_t original_strlen_res = strlen(test_string);
  ck_assert_int_eq(s21_strlen_res, original_strlen_res);
}
END_TEST

START_TEST(s21_strlen_test_3) {
  char test_string[1024] = "  '\0'  \n new line  ";
  s21_size_t s21_strlen_res = s21_strlen(test_string);
  s21_size_t original_strlen_res = strlen(test_string);
  ck_assert_int_eq(s21_strlen_res, original_strlen_res);
}
END_TEST

START_TEST(s21_strlen_test_4) {
  char test_string[1024] = " ";
  s21_size_t s21_strlen_res = s21_strlen(test_string);
  s21_size_t original_strlen_res = strlen(test_string);
  ck_assert_int_eq(s21_strlen_res, original_strlen_res);
}
END_TEST

START_TEST(s21_strlen_test_5) {
  char test_string[1024] = "";
  s21_size_t s21_strlen_res = s21_strlen(test_string);
  s21_size_t original_strlen_res = strlen(test_string);
  ck_assert_int_eq(s21_strlen_res, original_strlen_res);
}
END_TEST

START_TEST(s21_strlen_test_6) {
  char test_string[1024] = " \'\0'";
  s21_size_t s21_strlen_res = s21_strlen(test_string);
  s21_size_t original_strlen_res = strlen(test_string);
  ck_assert_int_eq(s21_strlen_res, original_strlen_res);
}
END_TEST

START_TEST(s21_strlen_test_7) {
  char test_string[1024] = "           ";
  s21_size_t s21_strlen_res = s21_strlen(test_string);
  s21_size_t original_strlen_res = strlen(test_string);
  ck_assert_int_eq(s21_strlen_res, original_strlen_res);
}
END_TEST

// s21_strstr
START_TEST(s21_strstr_test_1) {
  const char *haystack = "Hello, World!";
  const char *needle = "World";
  char *res_str = strstr(haystack, needle);
  char *s21_res_str = s21_strstr(haystack, needle);

  ck_assert_str_eq(s21_res_str, res_str);
}
END_TEST

START_TEST(s21_strstr_test_2) {
  const char *haystack = "somethingwrond  end";
  const char *needle = "  ";
  char *res_str = strstr(haystack, needle);
  char *s21_res_str = s21_strstr(haystack, needle);

  ck_assert_str_eq(s21_res_str, res_str);
}
END_TEST

START_TEST(s21_strstr_test_3) {
  const char *haystack = "hi< world and students";
  const char *needle = "ud";
  char *res_str = strstr(haystack, needle);
  char *s21_res_str = s21_strstr(haystack, needle);

  ck_assert_str_eq(s21_res_str, res_str);
}
END_TEST

START_TEST(s21_strstr_test_4) {
  const char *haystack = "hi< world and \n students";
  const char *needle = "\n";
  char *res_str = strstr(haystack, needle);
  char *s21_res_str = s21_strstr(haystack, needle);

  ck_assert_str_eq(s21_res_str, res_str);
}
END_TEST

START_TEST(s21_strstr_test_5) {
  const char *haystack = "Hello world , hello everyone";
  const char *needle = "lo everyone";
  char *res_str = strstr(haystack, needle);
  char *s21_res_str = s21_strstr(haystack, needle);

  ck_assert_str_eq(s21_res_str, res_str);
}
END_TEST

// s21_strtok
START_TEST(s21_strtok_test_1) {
  char str[1024] = "where is the token";
  const char *delim = " ";

  char *s21_token = s21_strtok(str, delim);
  char *token = strtok(str, delim);

  ck_assert_ptr_eq(s21_token, token);
}
END_TEST

START_TEST(s21_strtok_test_2) {
  char str[1024] = "where is the token";
  const char *delim = " i";

  char *s21_token = s21_strtok(str, delim);
  char *token = strtok(str, delim);

  ck_assert_ptr_eq(s21_token, token);
}
END_TEST

START_TEST(s21_strtok_test_3) {
  char str[1024] = "this is hello, world!";
  const char *delim = "i, ";

  char *s21_token = s21_strtok(str, delim);
  char *token = strtok(str, delim);

  ck_assert_ptr_eq(s21_token, token);
}
END_TEST

START_TEST(s21_strtok_test_4) {
  char str[1024] = "this is hello, world!";
  const char *delim = " ,!";

  char *s21_token = s21_strtok(str, delim);
  char *token = strtok(str, delim);

  ck_assert_ptr_eq(s21_token, token);
}
END_TEST

START_TEST(s21_strtok_test_5) {
  char str[1024] = "this is hello, world!";
  const char *delim = "!";

  char *s21_token = s21_strtok(str, delim);
  char *token = strtok(str, delim);

  ck_assert_ptr_eq(s21_token, token);
}
END_TEST

START_TEST(s21_strtok_test_6) {
  char str[1024] = "this is hello, world!";
  const char *delim = "N";

  char *s21_token = s21_strtok(str, delim);
  char *token = strtok(str, delim);

  ck_assert_ptr_eq(s21_token, token);
}
END_TEST

START_TEST(s21_strtok_test_7) {
  char str[1024] = "this, is, hello, world!";
  const char *delim = ",";

  char *s21_token = s21_strtok(str, delim);
  char *token = strtok(str, delim);

  ck_assert_ptr_eq(s21_token, token);
}
END_TEST

// s21_strerror
START_TEST(s21_strerror_test_1) {
  int n = 3;
  ck_assert_str_eq(strerror(n), s21_strerror(n));
}
END_TEST

START_TEST(s21_strerror_test_2) {
  int n = 1000;
  ck_assert_str_eq(strerror(n), s21_strerror(n));
}
END_TEST

START_TEST(s21_strerror_test_3) {
  int n = 0;
  ck_assert_str_eq(strerror(n), s21_strerror(n));
}
END_TEST

START_TEST(s21_strerror_test_4) {
  int n = 13;
  ck_assert_str_eq(strerror(n), s21_strerror(n));
}
END_TEST

START_TEST(s21_strerror_test_5) {
  int n = 17;
  ck_assert_str_eq(strerror(n), s21_strerror(n));
}
END_TEST

START_TEST(s21_strerror_test_6) {
  int n = 5;
  ck_assert_str_eq(strerror(n), s21_strerror(n));
}
END_TEST

START_TEST(s21_strerror_test_7) {
  int n = 7;
  ck_assert_str_eq(strerror(n), s21_strerror(n));
}
END_TEST

// s21_strrchr
START_TEST(s21_strrchr_test_1) {
  const char *str = "Hello";
  char ch = 't';
  char *s21_str_pointer = s21_strrchr(str, ch);
  char *str_pointer = strrchr(str, ch);

  ck_assert_ptr_eq(s21_str_pointer, str_pointer);
}
END_TEST

START_TEST(s21_strrchr_test_2) {
  const char *str = "Hello";
  char ch = 'H';
  char *s21_str_pointer = s21_strrchr(str, ch);
  char *str_pointer = strrchr(str, ch);

  ck_assert_ptr_eq(s21_str_pointer, str_pointer);
}
END_TEST

START_TEST(s21_strrchr_test_3) {
  const char *str = "Hello ";
  char ch = ' ';
  char *s21_str_pointer = s21_strrchr(str, ch);
  char *str_pointer = strrchr(str, ch);

  ck_assert_ptr_eq(s21_str_pointer, str_pointer);
}
END_TEST

START_TEST(s21_strrchr_test_4) {
  const char *str = "\n  ";
  char ch = ' ';
  char *s21_str_pointer = s21_strrchr(str, ch);
  char *str_pointer = strrchr(str, ch);

  ck_assert_ptr_eq(s21_str_pointer, str_pointer);
}
END_TEST

START_TEST(s21_strrchr_test_5) {
  const char *str = "   ";
  char ch = ' ';
  char *s21_str_pointer = s21_strrchr(str, ch);
  char *str_pointer = strrchr(str, ch);

  ck_assert_ptr_eq(s21_str_pointer, str_pointer);
}
END_TEST

START_TEST(s21_strrchr_test_6) {
  const char *str = "   end";
  char ch = 'd';
  char *s21_str_pointer = s21_strrchr(str, ch);
  char *str_pointer = strrchr(str, ch);

  ck_assert_ptr_eq(s21_str_pointer, str_pointer);
}
END_TEST

START_TEST(s21_strrchr_test_7) {
  const char *str = "   end";
  char ch = 'N';
  char *s21_str_pointer = s21_strrchr(str, ch);
  char *str_pointer = strrchr(str, ch);

  ck_assert_ptr_eq(s21_str_pointer, str_pointer);
}
END_TEST

// s21_strpbrk
START_TEST(s21_strpbrk_test_1) {
  char str1[] = "Zekkert";
  char str2[] = "Zekkert";
  ck_assert_pstr_eq(strpbrk(str1, str2), s21_strpbrk(str1, str2));
}
END_TEST

START_TEST(s21_strpbrk_test_2) {
  char str1[] = "ZZZekkert";
  char str2[] = "k";
  ck_assert_pstr_eq(strpbrk(str1, str2), s21_strpbrk(str1, str2));
}
END_TEST

START_TEST(s21_strpbrk_test_3) {
  char str1[] = "";
  char str2[] = "";
  ck_assert_pstr_eq(strpbrk(str1, str2), s21_strpbrk(str1, str2));
}
END_TEST

START_TEST(s21_strpbrk_test_4) {
  char str1[] = "\0";
  char str2[] = "";
  ck_assert_pstr_eq(strpbrk(str1, str2), s21_strpbrk(str1, str2));
}
END_TEST

START_TEST(s21_strpbrk_test_5) {
  char str1[] = "123";
  char str2[] = "1";
  ck_assert_pstr_eq(strpbrk(str1, str2), s21_strpbrk(str1, str2));
}
END_TEST

START_TEST(s21_strpbrk_test_6) {
  char str1[] = "1234567890";
  char str2[] = "67890";
  ck_assert_pstr_eq(strpbrk(str1, str2), s21_strpbrk(str1, str2));
}
END_TEST

START_TEST(s21_strpbrk_test_7) {
  char str1[] = "123123";
  char str2[] = "7";
  ck_assert_pstr_eq(strpbrk(str1, str2), s21_strpbrk(str1, str2));
}
END_TEST

// s21_sprintf
START_TEST(sprintf_test_c_1) {
  char s21_buffer[1024];
  char buffer[1024];
  const char *format = "%c";
  char c = '1';

  int s21_res = s21_sprintf(s21_buffer, format, c);
  int res = sprintf(buffer, format, c);

  ck_assert_int_eq(s21_res, res);
  ck_assert_str_eq(s21_buffer, buffer);
}
END_TEST

START_TEST(sprintf_test_c_2) {
  char s21_buffer[1024];
  char buffer[1024];
  const char *format = "hello World%c\n today is good day %.3lc";
  char c = '!';

  int s21_res = s21_sprintf(s21_buffer, format, c, c);
  int res = sprintf(buffer, format, c, c);

  ck_assert_int_eq(s21_res, res);
  ck_assert_str_eq(s21_buffer, buffer);
}
END_TEST

START_TEST(sprintf_test_c_3) {
  char s21_buffer[1024];
  char buffer[1024];
  const char *format = "hello World%c\n today is good day %2lc\n";
  char c = '!';

  int s21_res = s21_sprintf(s21_buffer, format, c, c);
  int res = sprintf(buffer, format, c, c);

  ck_assert_int_eq(s21_res, res);
  ck_assert_str_eq(s21_buffer, buffer);
}
END_TEST

START_TEST(sprintf_test_c_4) {
  char s21_buffer[1024];
  char buffer[1024];
  const char *format = "hi %-10lc";
  char c = '!';

  int s21_res = s21_sprintf(s21_buffer, format, c);
  int res = sprintf(buffer, format, c);

  ck_assert_int_eq(s21_res, res);
  ck_assert_str_eq(s21_buffer, buffer);
}
END_TEST

START_TEST(sprintf_test_c_5) {
  char s21_buffer[1024];
  char buffer[1024];
  const char *format = "hi %+3lc world";
  char c = '!';

  int s21_res = s21_sprintf(s21_buffer, format, c);
  int res = sprintf(buffer, format, c);

  ck_assert_int_eq(s21_res, res);
  ck_assert_str_eq(s21_buffer, buffer);
}
END_TEST

START_TEST(sprintf_test_c_6) {
  char s21_buffer[1024];
  char buffer[1024];
  const char *format = "hi % 3hc world";
  char c = '!';

  int s21_res = s21_sprintf(s21_buffer, format, c);
  int res = sprintf(buffer, format, c);

  ck_assert_int_eq(s21_res, res);
  ck_assert_str_eq(s21_buffer, buffer);
}
END_TEST

START_TEST(sprintf_test_d_1) {
  char s21_buffer[1024];
  char buffer[1024];
  const char *format = "my age is %-10d, im igor";

  int s21_res = s21_sprintf(s21_buffer, format, 154);
  int res = sprintf(buffer, format, 154);

  ck_assert_int_eq(s21_res, res);
  ck_assert_str_eq(s21_buffer, buffer);
}
END_TEST

START_TEST(sprintf_test_d_2) {
  char s21_buffer[1024];
  char buffer[1024];
  const char *format = "my age is %+10d, im schmell";

  int s21_res = s21_sprintf(s21_buffer, format, 12312321);
  int res = sprintf(buffer, format, 12312321);

  ck_assert_int_eq(s21_res, res);
  ck_assert_str_eq(s21_buffer, buffer);
}
END_TEST
START_TEST(sprintf_test_d_3) {
  char s21_buffer[1024];
  char buffer[1024];
  const char *format = "user age: % 6.1ld \n age of system:%-10.7d";

  int s21_res = s21_sprintf(s21_buffer, format, 12312321, 1211);
  int res = sprintf(buffer, format, 12312321, 1211);

  ck_assert_int_eq(s21_res, res);
  ck_assert_str_eq(s21_buffer, buffer);
}
END_TEST

START_TEST(sprintf_test_d_4) {
  char s21_buffer[1024];
  char buffer[1024];
  const char *format = "user age: % 6.1ld \n age of system:%-10.7d";

  int s21_res = s21_sprintf(s21_buffer, format, 12312321, 1211);
  int res = sprintf(buffer, format, 12312321, 1211);

  ck_assert_int_eq(s21_res, res);
  ck_assert_str_eq(s21_buffer, buffer);
}
END_TEST

START_TEST(sprintf_test_d_5) {
  char s21_buffer[1024];
  char buffer[1024];
  const char *format = "user age: % 6.1d \n age of system:%-2.7hd";

  int s21_res = s21_sprintf(s21_buffer, format, 12312321, 1211);
  int res = sprintf(buffer, format, 12312321, 1211);

  ck_assert_int_eq(s21_res, res);
  ck_assert_str_eq(s21_buffer, buffer);
}
END_TEST

START_TEST(sprintf_test_d_7) {
  char s21_buffer[1024];
  char buffer[1024];
  const char *format = "%d";
  int s21_res = s21_sprintf(s21_buffer, format, 0);
  int res = sprintf(buffer, format, 0);

  ck_assert_int_eq(s21_res, res);
  ck_assert_str_eq(s21_buffer, buffer);
}
END_TEST

START_TEST(sprintf_test_d_9) {
  char s21_buffer[1024];
  char buffer[1024];
  const char *format = "%d";

  int val = -12345;

  int s21_res = s21_sprintf(s21_buffer, format, val);
  int res = sprintf(buffer, format, val);

  ck_assert_int_eq(s21_res, res);
  ck_assert_str_eq(s21_buffer, buffer);
}
END_TEST

START_TEST(sprintf_test_f_1) {
  char s21_buffer[1024];
  char buffer[1024];
  const char *format = "user age: %f";

  int s21_res = s21_sprintf(s21_buffer, format, 1000);
  int res = sprintf(buffer, format, 1000);

  ck_assert_int_eq(s21_res, res);
  ck_assert_str_eq(s21_buffer, buffer);
}
END_TEST

START_TEST(sprintf_test_f_2) {
  char s21_buffer[1024];
  char buffer[1024];
  const char *format = "user age: %.4f";

  int s21_res = s21_sprintf(s21_buffer, format, 1);
  int res = sprintf(buffer, format, 1);

  ck_assert_int_eq(s21_res, res);
  ck_assert_str_eq(s21_buffer, buffer);
}
END_TEST

START_TEST(sprintf_test_f_3) {
  char s21_buffer[1024];
  char buffer[1024];
  const char *format = "user age: %10.4f";

  int s21_res = s21_sprintf(s21_buffer, format, 5.01);
  int res = sprintf(buffer, format, 5.01);

  ck_assert_int_eq(s21_res, res);
  ck_assert_str_eq(s21_buffer, buffer);
}
END_TEST

START_TEST(sprintf_test_f_4) {
  char s21_buffer[1024];
  char buffer[1024];
  const char *format = "user age: %4.10f";

  int s21_res = s21_sprintf(s21_buffer, format, 5.01);
  int res = sprintf(buffer, format, 5.01);

  ck_assert_int_eq(s21_res, res);
  ck_assert_str_eq(s21_buffer, buffer);
}
END_TEST

START_TEST(sprintf_test_f_5) {
  char s21_buffer[1024];
  char buffer[1024];
  const char *format = "user age: %-5.4ff";

  int s21_res = s21_sprintf(s21_buffer, format, 5.0101);
  int res = sprintf(buffer, format, 5.0101);

  ck_assert_int_eq(s21_res, res);
  ck_assert_str_eq(s21_buffer, buffer);
}
END_TEST

START_TEST(sprintf_test_s_1) {
  char s21_buffer[1024];
  char buffer[1024];
  const char *format = "user name: %s";

  int s21_res = s21_sprintf(s21_buffer, format, "bombordilo crocodilo");
  int res = sprintf(buffer, format, "bombordilo crocodilo");

  ck_assert_int_eq(s21_res, res);
  ck_assert_str_eq(s21_buffer, buffer);
}
END_TEST

START_TEST(sprintf_test_s_2) {
  char s21_buffer[1024];
  char buffer[1024];
  const char *format = "user name: %5.1s";

  int s21_res = s21_sprintf(s21_buffer, format, "bombordilo crocodilo");
  int res = sprintf(buffer, format, "bombordilo crocodilo");

  ck_assert_int_eq(s21_res, res);
  ck_assert_str_eq(s21_buffer, buffer);
}
END_TEST

START_TEST(sprintf_test_s_3) {
  char s21_buffer[1024];
  char buffer[1024];
  const char *format = "user name: %5.10hs";

  int s21_res = s21_sprintf(s21_buffer, format, "bombordilo crocodilo");
  int res = sprintf(buffer, format, "bombordilo crocodilo");

  ck_assert_int_eq(s21_res, res);
  ck_assert_str_eq(s21_buffer, buffer);
}
END_TEST

START_TEST(sprintf_test_s_4) {
  char s21_buffer[1024];
  char buffer[1024];
  const char *format = "user name: %-20.10hs";

  int s21_res = s21_sprintf(s21_buffer, format, "bombordilo crocodilo");
  int res = sprintf(buffer, format, "bombordilo crocodilo");

  ck_assert_int_eq(s21_res, res);
  ck_assert_str_eq(s21_buffer, buffer);
}
END_TEST

START_TEST(sprintf_test_s_5) {
  char s21_buffer[1024];
  char buffer[1024];
  const char *format = "user name: % 20.10hs";

  int s21_res = s21_sprintf(s21_buffer, format, "bombordilo crocodilo");
  int res = sprintf(buffer, format, "bombordilo crocodilo");

  ck_assert_int_eq(s21_res, res);
  ck_assert_str_eq(s21_buffer, buffer);
}
END_TEST

START_TEST(sprintf_test_s_6) {
  char s21_buffer[1024];
  char buffer[1024];
  const char *format = "str: %s";
  char *str = NULL;

  int s21_res = s21_sprintf(s21_buffer, format, str);
  int res = sprintf(buffer, format, str);

  ck_assert_int_eq(s21_res, res);
  ck_assert_str_eq(s21_buffer, buffer);
}
END_TEST

START_TEST(sprintf_test_s_7) {
  char s21_buffer[1024];
  char buffer[1024];
  const char *format = "wstr: %ls";
  wchar_t *wstr = NULL;

  int s21_res = s21_sprintf(s21_buffer, format, wstr);
  int res = sprintf(buffer, format, wstr);

  ck_assert_int_eq(s21_res, res);
  ck_assert_str_eq(s21_buffer, buffer);
}
END_TEST

START_TEST(sprintf_test_u_5) {
  char s21_buffer[100] = {0};
  char buffer[100] = {0};

  int s21_res = s21_sprintf(s21_buffer, " %%lu: %lu...", ULONG_MAX + 1);
  int res = sprintf(buffer, " %%lu: %lu...", ULONG_MAX + 1);

  ck_assert_int_eq(s21_res, res);
  ck_assert_str_eq(s21_buffer, buffer);
}
END_TEST

START_TEST(sprintf_test_u_6) {
  char s21_buffer[100] = {0};
  char buffer[100] = {0};

  unsigned long val = ULONG_MAX;
  char *format = " %%lu: %5.10lu...";

  int s21_res = s21_sprintf(s21_buffer, format, val);
  int res = sprintf(buffer, format, val);

  ck_assert_int_eq(s21_res, res);
  ck_assert_str_eq(s21_buffer, buffer);
}
END_TEST

START_TEST(sprintf_test_percent_1) {
  char s21_buffer[1024];
  char buffer[1024];

  char *format = "%%hello %d\n";
  int s21_res = s21_sprintf(s21_buffer, format, 41);
  int res = sprintf(buffer, format, 41);

  ck_assert_int_eq(s21_res, res);
  ck_assert_str_eq(s21_buffer, buffer);
}
END_TEST

START_TEST(sprintf_test_percent_2) {
  char s21_buffer[1024];
  char buffer[1024];

  char *format = "%%hello %-5.10d\n";
  int s21_res = s21_sprintf(s21_buffer, format, 41);
  int res = sprintf(buffer, format, 41);

  ck_assert_int_eq(s21_res, res);
  ck_assert_str_eq(s21_buffer, buffer);
}
END_TEST

START_TEST(test_upper_basic) {
  char *res = (char *)s21_to_upper("aBcD123!");
  ck_assert_str_eq(res, "ABCD123!");
  free(res);
}
END_TEST

START_TEST(test_upper_empty_and_null) {
  char *res1 = (char *)s21_to_upper("");
  ck_assert_str_eq(res1, "");
  free(res1);

  void *res2 = s21_to_upper(NULL);
  ck_assert_ptr_null(res2);
}
END_TEST

START_TEST(test_lower_basic) {
  char *res = (char *)s21_to_lower("HeLLo, WoRLD!");
  ck_assert_str_eq(res, "hello, world!");
  free(res);
}
END_TEST

// --- insert ---
START_TEST(test_insert_middle) {
  char *res = (char *)s21_insert("abcd", "XY", 2);
  ck_assert_str_eq(res, "abXYcd");
  free(res);
}
END_TEST

START_TEST(test_insert_edges_and_oob) {
  char *a = (char *)s21_insert("abcd", "XY", 0);  // в начало
  ck_assert_str_eq(a, "XYabcd");
  free(a);

  char *b = (char *)s21_insert("abcd", "XY", 4);  // в конец
  ck_assert_str_eq(b, "abcdXY");
  free(b);

  void *bad = s21_insert("abcd", "XY", 5);  // вне диапазона
  ck_assert_ptr_null(bad);
}
END_TEST

START_TEST(test_insert_empty_inserted) {
  char *res = (char *)s21_insert("abcd", "", 3);
  ck_assert_str_eq(res, "abcd");
  free(res);
}
END_TEST

// --- trim ---
START_TEST(test_trim_spaces) {
  char *res = (char *)s21_trim("   hello  world  ", " ");
  ck_assert_str_eq(res, "hello  world");
  free(res);
}
END_TEST

START_TEST(test_trim_all_becomes_empty) {
  char *res = (char *)s21_trim("xxx", "x");
  ck_assert_str_eq(res, "");
  ck_assert_int_eq((int)strlen(res), 0);
  free(res);
}
END_TEST

START_TEST(test_trim_default_whitespace_when_null) {
  char *res =
      (char *)s21_trim("\t\n  hi \r\n", NULL);  // по умолчанию пробельные
  ck_assert_str_eq(res, "hi");
  free(res);
}
END_TEST

// ---------- Литералы / пробелы / %% ----------
START_TEST(literals_and_percent) {
  int n1, n2;
  char in[] = "A   hello%";
  char c1 = '\0';
  char s1[16] = {0};
  char c2 = '\0';
  char s2[16] = {0};

  n1 = s21_sscanf(in, "%c  %s%%", &c1, s1);
  n2 = sscanf(in, "%c  %s%%", &c2, s2);

  CK_EQ_INT(n1, n2);
  ck_assert_int_eq(c1, c2);
  ck_assert_str_eq(s1, s2);
}
END_TEST

// ---------- %c ----------
START_TEST(spec_c_basic) {
  char cA = 0, cB = 0;
  int n1 = s21_sscanf("   X", " %c", &cA);
  int n2 = sscanf("   X", " %c", &cB);
  CK_EQ_INT(n1, n2);
  ck_assert_int_eq(cA, cB);
}
END_TEST

START_TEST(spec_c_width) {
  char buf1[8] = {0}, buf2[8] = {0};
  int n1 = s21_sscanf("abcdef", "%3c", buf1);
  int n2 = sscanf("abcdef", "%3c", buf2);
  CK_EQ_INT(n1, n2);
  ck_assert_int_eq(memcmp(buf1, buf2, 3), 0);
}
END_TEST

START_TEST(spec_c_suppress) {
  int n1 = s21_sscanf("Q", "%*c");
  int n2 = sscanf("Q", "%*c");
  CK_EQ_INT(n1, n2);  // оба 0 — присваиваний нет
}
END_TEST

// ---------- %s ----------
START_TEST(spec_s_basic) {
  char a1[16] = {0}, a2[16] = {0};
  int n1 = s21_sscanf("   foo bar", "%s", a1);
  int n2 = sscanf("   foo bar", "%s", a2);
  CK_EQ_INT(n1, n2);
  ck_assert_str_eq(a1, a2);
}
END_TEST

START_TEST(spec_s_width) {
  char a1[16] = {0}, a2[16] = {0};
  int n1 = s21_sscanf("foobar", "%3s", a1);
  int n2 = sscanf("foobar", "%3s", a2);
  CK_EQ_INT(n1, n2);
  ck_assert_str_eq(a1, a2);  // "foo"
}
END_TEST

START_TEST(spec_s_suppress) {
  char out[8] = {'Z', 0};
  int n1 = s21_sscanf("hello world", "%*s %s", out);
  char exp[8] = {0};
  int n2 = sscanf("hello world", "%*s %s", exp);
  CK_EQ_INT(n1, n2);
  ck_assert_str_eq(out, exp);  // "world"
}
END_TEST

// ---------- %d ----------
START_TEST(spec_d_basic_and_width) {
  int a1 = 0, b1 = 0, a2 = 0, b2 = 0;
  int n1 = s21_sscanf("  -12345 6789", "%d %3d", &a1, &b1);
  int n2 = sscanf("  -12345 6789", "%d %3d", &a2, &b2);
  CK_EQ_INT(n1, n2);
  ck_assert_int_eq(a1, a2);
  ck_assert_int_eq(b1, b2);  // второе должно быть 678
}
END_TEST

START_TEST(spec_d_fail_no_digits) {
  int a1 = 42, a2 = 42;
  int n1 = s21_sscanf("abc", "%d", &a1);
  int n2 = sscanf("abc", "%d", &a2);
  CK_EQ_INT(n1, n2);  // оба 0
}
END_TEST

// ---------- %i ----------
START_TEST(spec_i_auto_base) {
  int a1 = 0, b1 = 0, c1 = 0, a2 = 0, b2 = 0, c2 = 0;
  int n1 = s21_sscanf("0x1f 077 42", "%i %i %i", &a1, &b1, &c1);
  int n2 = sscanf("0x1f 077 42", "%i %i %i", &a2, &b2, &c2);
  CK_EQ_INT(n1, n2);
  ck_assert_int_eq(a1, a2);  // 31
  ck_assert_int_eq(b1, b2);  // 63
  ck_assert_int_eq(c1, c2);  // 42
}
END_TEST

// ---------- %u ----------
START_TEST(spec_u_basic) {
  unsigned u1 = 0, u2 = 0;
  int n1 = s21_sscanf("4294967295", "%u", &u1);
  int n2 = sscanf("4294967295", "%u", &u2);
  CK_EQ_INT(n1, n2);
  ck_assert_int_eq(u1, u2);
}
END_TEST

START_TEST(spec_u_with_sign) {
  unsigned u1 = 0, u2 = 0;
  int n1 = s21_sscanf("-10", "%u", &u1);
  int n2 = sscanf("-10", "%u", &u2);
  CK_EQ_INT(n1, n2);
  ck_assert_int_eq(u1, u2);
}
END_TEST

// ---------- %f ----------
START_TEST(spec_f_basic) {
  float f1 = 0, f2 = 0;
  int n1 = s21_sscanf("  -12.5", "%f", &f1);
  int n2 = sscanf("  -12.5", "%f", &f2);
  CK_EQ_INT(n1, n2);
  CK_EQ_DBL(f1, f2, 1e-7);
}
END_TEST

START_TEST(spec_f_fail_no_digits) {
  float f1 = 1.0f, f2 = 1.0f;
  int n1 = s21_sscanf("e10", "%f", &f1);
  int n2 = sscanf("e10", "%f", &f2);
  CK_EQ_INT(n1, n2);  // оба 0
}
END_TEST

Suite *math_suite(void) {
  Suite *s = suite_create("s21_string_Tests");
  TCase *tc = tcase_create("basic");

  // 1 - MEMCHR
  tcase_add_test(tc, s21_memchr_test_1);
  tcase_add_test(tc, s21_memchr_test_2);
  tcase_add_test(tc, s21_memchr_test_3);
  tcase_add_test(tc, s21_memchr_test_4);
  tcase_add_test(tc, s21_memchr_test_5);
  tcase_add_test(tc, s21_memchr_test_6);
  tcase_add_test(tc, s21_memchr_test_7);

  // 2 - MEMCMP
  tcase_add_test(tc, s21_memcmp_test_1);
  tcase_add_test(tc, s21_memcmp_test_2);
  tcase_add_test(tc, s21_memcmp_test_3);
  tcase_add_test(tc, s21_memcmp_test_4);
  tcase_add_test(tc, s21_memcmp_test_5);
  tcase_add_test(tc, s21_memcmp_test_6);
  tcase_add_test(tc, s21_memcmp_test_7);

  // 3 - MEMCPY
  tcase_add_test(tc, s21_memcpy_test_1);
  tcase_add_test(tc, s21_memcpy_test_2);
  tcase_add_test(tc, s21_memcpy_test_3);
  tcase_add_test(tc, s21_memcpy_test_4);

  // 4 - MEMSET
  tcase_add_test(tc, s21_memset_test_1);
  tcase_add_test(tc, s21_memset_test_2);
  tcase_add_test(tc, s21_memset_test_3);
  tcase_add_test(tc, s21_memset_test_4);

  // 5 - STRNCAT
  tcase_add_test(tc, s21_strncat_test_1);
  tcase_add_test(tc, s21_strncat_test_2);
  tcase_add_test(tc, s21_strncat_test_3);
  tcase_add_test(tc, s21_strncat_test_4);
  tcase_add_test(tc, s21_strncat_test_5);
  tcase_add_test(tc, s21_strncat_test_6);
  tcase_add_test(tc, s21_strncat_test_7);

  // 6 - STRCHR
  tcase_add_test(tc, s21_strchr_test_1);
  tcase_add_test(tc, s21_strchr_test_2);
  tcase_add_test(tc, s21_strchr_test_3);
  tcase_add_test(tc, s21_strchr_test_4);
  tcase_add_test(tc, s21_strchr_test_5);
  tcase_add_test(tc, s21_strchr_test_6);
  tcase_add_test(tc, s21_strchr_test_7);

  // 7 - STRNCMP
  tcase_add_test(tc, s21_strncmp_test_1);
  tcase_add_test(tc, s21_strncmp_test_2);
  tcase_add_test(tc, s21_strncmp_test_3);
  tcase_add_test(tc, s21_strncmp_test_4);
  tcase_add_test(tc, s21_strncmp_test_5);

  // 8 - STRNCPY
  tcase_add_test(tc, s21_strncpy_test_1);
  tcase_add_test(tc, s21_strncpy_test_2);
  tcase_add_test(tc, s21_strncpy_test_3);
  tcase_add_test(tc, s21_strncpy_test_4);
  tcase_add_test(tc, s21_strncpy_test_5);

  // 9 - STRCSPN
  tcase_add_test(tc, s21_strcspn_test_1);
  tcase_add_test(tc, s21_strcspn_test_2);
  tcase_add_test(tc, s21_strcspn_test_3);
  tcase_add_test(tc, s21_strcspn_test_4);
  tcase_add_test(tc, s21_strcspn_test_5);
  tcase_add_test(tc, s21_strcspn_test_6);
  tcase_add_test(tc, s21_strcspn_test_7);
  tcase_add_test(tc, s21_strcspn_test_8);

  // 10 - STRERROR
  tcase_add_test(tc, s21_strerror_test_1);
  tcase_add_test(tc, s21_strerror_test_2);
  tcase_add_test(tc, s21_strerror_test_3);
  tcase_add_test(tc, s21_strerror_test_4);
  tcase_add_test(tc, s21_strerror_test_5);
  tcase_add_test(tc, s21_strerror_test_6);
  tcase_add_test(tc, s21_strerror_test_7);

  // 11 - STRLEN
  tcase_add_test(tc, s21_strlen_test_1);
  tcase_add_test(tc, s21_strlen_test_2);
  tcase_add_test(tc, s21_strlen_test_3);
  tcase_add_test(tc, s21_strlen_test_4);
  tcase_add_test(tc, s21_strlen_test_5);
  tcase_add_test(tc, s21_strlen_test_6);
  tcase_add_test(tc, s21_strlen_test_7);

  // 12 - STRPBRK
  tcase_add_test(tc, s21_strpbrk_test_1);
  tcase_add_test(tc, s21_strpbrk_test_2);
  tcase_add_test(tc, s21_strpbrk_test_3);
  tcase_add_test(tc, s21_strpbrk_test_4);
  tcase_add_test(tc, s21_strpbrk_test_5);
  tcase_add_test(tc, s21_strpbrk_test_6);
  tcase_add_test(tc, s21_strpbrk_test_7);

  // 13 - STRRCHR
  tcase_add_test(tc, s21_strrchr_test_1);
  tcase_add_test(tc, s21_strrchr_test_2);
  tcase_add_test(tc, s21_strrchr_test_3);
  tcase_add_test(tc, s21_strrchr_test_4);
  tcase_add_test(tc, s21_strrchr_test_5);
  tcase_add_test(tc, s21_strrchr_test_6);
  tcase_add_test(tc, s21_strrchr_test_7);

  // 14 - STRSTR
  tcase_add_test(tc, s21_strstr_test_1);
  tcase_add_test(tc, s21_strstr_test_2);
  tcase_add_test(tc, s21_strstr_test_3);
  tcase_add_test(tc, s21_strstr_test_4);
  tcase_add_test(tc, s21_strstr_test_5);

  // 15 - STRTOK
  tcase_add_test(tc, s21_strtok_test_1);
  tcase_add_test(tc, s21_strtok_test_2);
  tcase_add_test(tc, s21_strtok_test_3);
  tcase_add_test(tc, s21_strtok_test_4);
  tcase_add_test(tc, s21_strtok_test_5);
  tcase_add_test(tc, s21_strtok_test_6);
  tcase_add_test(tc, s21_strtok_test_7);

  suite_add_tcase(s, tc);
  return s;
}

Suite *s21_sprintf_suite(void) {
  // String functions Suite and Tcase declaration
  Suite *s21_sprintf_suite;
  TCase *s21_sprintf_cases;

  // String functions Suite and Tcase initialization

  s21_sprintf_suite = suite_create("s21_sprintf_suite");
  s21_sprintf_cases = tcase_create("s21_sprintf_cases");

  tcase_add_test(s21_sprintf_cases, sprintf_test_c_1);
  tcase_add_test(s21_sprintf_cases, sprintf_test_c_2);
  tcase_add_test(s21_sprintf_cases, sprintf_test_c_3);
  tcase_add_test(s21_sprintf_cases, sprintf_test_c_4);
  tcase_add_test(s21_sprintf_cases, sprintf_test_c_5);
  tcase_add_test(s21_sprintf_cases, sprintf_test_c_6);

  tcase_add_test(s21_sprintf_cases, sprintf_test_d_1);
  tcase_add_test(s21_sprintf_cases, sprintf_test_d_2);
  tcase_add_test(s21_sprintf_cases, sprintf_test_d_3);
  tcase_add_test(s21_sprintf_cases, sprintf_test_d_4);
  tcase_add_test(s21_sprintf_cases, sprintf_test_d_5);
  tcase_add_test(s21_sprintf_cases, sprintf_test_d_7);
  tcase_add_test(s21_sprintf_cases, sprintf_test_d_9);

  tcase_add_test(s21_sprintf_cases, sprintf_test_f_1);
  tcase_add_test(s21_sprintf_cases, sprintf_test_f_2);
  tcase_add_test(s21_sprintf_cases, sprintf_test_f_3);
  tcase_add_test(s21_sprintf_cases, sprintf_test_f_4);
  tcase_add_test(s21_sprintf_cases, sprintf_test_f_5);

  tcase_add_test(s21_sprintf_cases, sprintf_test_s_1);
  tcase_add_test(s21_sprintf_cases, sprintf_test_s_2);
  tcase_add_test(s21_sprintf_cases, sprintf_test_s_3);
  tcase_add_test(s21_sprintf_cases, sprintf_test_s_4);
  tcase_add_test(s21_sprintf_cases, sprintf_test_s_5);
  tcase_add_test(s21_sprintf_cases, sprintf_test_s_6);
  tcase_add_test(s21_sprintf_cases, sprintf_test_s_7);

  tcase_add_test(s21_sprintf_cases, sprintf_test_u_5);
  tcase_add_test(s21_sprintf_cases, sprintf_test_u_6);

  tcase_add_test(s21_sprintf_cases, sprintf_test_percent_1);
  tcase_add_test(s21_sprintf_cases, sprintf_test_percent_2);

  suite_add_tcase(s21_sprintf_suite, s21_sprintf_cases);
  return s21_sprintf_suite;
}

Suite *s21_string_extra_suite(void) {
  Suite *s = suite_create("s21_string_extra");

  TCase *tc_upper_lower = tcase_create("upper_lower");
  tcase_add_test(tc_upper_lower, test_upper_basic);
  tcase_add_test(tc_upper_lower, test_lower_basic);
  tcase_add_test(tc_upper_lower, test_upper_empty_and_null);
  suite_add_tcase(s, tc_upper_lower);

  TCase *tc_insert = tcase_create("insert");
  tcase_add_test(tc_insert, test_insert_middle);
  tcase_add_test(tc_insert, test_insert_edges_and_oob);
  tcase_add_test(tc_insert, test_insert_empty_inserted);
  suite_add_tcase(s, tc_insert);

  TCase *tc_trim = tcase_create("trim");
  tcase_add_test(tc_trim, test_trim_spaces);
  tcase_add_test(tc_trim, test_trim_all_becomes_empty);
  tcase_add_test(tc_trim, test_trim_default_whitespace_when_null);
  suite_add_tcase(s, tc_trim);

  return s;
}

Suite *sscanf_basic_suite(void) {
  Suite *s = suite_create("s21_sscanf_basic");

  TCase *tc_lit = tcase_create("literals");
  tcase_add_test(tc_lit, literals_and_percent);
  suite_add_tcase(s, tc_lit);

  TCase *tc_c = tcase_create("spec_c");
  tcase_add_test(tc_c, spec_c_basic);
  tcase_add_test(tc_c, spec_c_width);
  tcase_add_test(tc_c, spec_c_suppress);
  suite_add_tcase(s, tc_c);

  TCase *tc_s = tcase_create("spec_s");
  tcase_add_test(tc_s, spec_s_basic);
  tcase_add_test(tc_s, spec_s_width);
  tcase_add_test(tc_s, spec_s_suppress);
  suite_add_tcase(s, tc_s);

  TCase *tc_d = tcase_create("spec_d");
  tcase_add_test(tc_d, spec_d_basic_and_width);
  tcase_add_test(tc_d, spec_d_fail_no_digits);
  suite_add_tcase(s, tc_d);

  TCase *tc_i = tcase_create("spec_i");
  tcase_add_test(tc_i, spec_i_auto_base);
  suite_add_tcase(s, tc_i);

  TCase *tc_u = tcase_create("spec_u");
  tcase_add_test(tc_u, spec_u_basic);
  tcase_add_test(tc_u, spec_u_with_sign);
  suite_add_tcase(s, tc_u);

  TCase *tc_f = tcase_create("spec_f");
  tcase_add_test(tc_f, spec_f_basic);
  tcase_add_test(tc_f, spec_f_fail_no_digits);
  suite_add_tcase(s, tc_f);

  return s;
}

int main(void) {
  SRunner *sr = srunner_create(math_suite());
  srunner_run_all(sr, CK_VERBOSE);
  int nf = srunner_ntests_failed(sr);
  srunner_free(sr);

  sr = srunner_create(s21_sprintf_suite());
  srunner_run_all(sr, CK_VERBOSE);
  nf = srunner_ntests_failed(sr);
  srunner_free(sr);

  sr = srunner_create(s21_string_extra_suite());
  srunner_run_all(sr, CK_VERBOSE);
  nf = srunner_ntests_failed(sr);
  srunner_free(sr);

  sr = srunner_create(sscanf_basic_suite());
  srunner_run_all(sr, CK_VERBOSE);
  nf = srunner_ntests_failed(sr);
  srunner_free(sr);

  return (nf == 0) ? 0 : 1;
}