
int s21_buf_putc(char *dst, int *pos, char c) {
  dst[*pos] = c;
  (*pos)++;
  return 1;
}

int s21_buf_putnchar(char *dst, int *pos, char c, int count) {
  if (count <= 0) return 0;
  int w = 0;
  for (int i = 0; i < count; i++) {
    dst[*pos] = c;
    (*pos)++;
    w++;
  }
  return w;
}

int s21_buf_puts_lim(char *dst, int *pos, const char *s, int limit) {
  const char *src = s ? s : "(null)";
  int w = 0;

  if (limit < 0) {
    while (*src) {
      dst[*pos] = *src;
      (*pos)++;
      src++;
      w++;
    }
  } else {
    while (*src && w < limit) {
      dst[*pos] = *src;
      (*pos)++;
      src++;
      w++;
    }
  }
  return w;
}