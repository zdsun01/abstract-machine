#include <klib.h>
#include <klib-macros.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

#if !defined(__ISA_NATIVE__) || defined(__NATIVE_USE_KLIB__)

size_t strlen(const char *s) {
  size_t len = 0;
  while (s[len] != '\0') {
    len++;
  }
  return len;
}

char *strcpy(char *dst, const char *src) {
  char *stringStart = dst;
  while(*src != '\0') {
    *dst = *src;
    dst++;
    src++;
  }
  *dst = '\0';
  return stringStart;
}

char *strncpy(char *dst, const char *src, size_t n) {
  char *stringStart = dst;
  size_t i = 0;
  for (; i < n && *(src + i) != '\0'; i++) {
    *(dst + i) = *(src + i);
  }
  //src长度小于n, '\0'来填充
  for (; i < n; i++) {
    *(dst + i) = '\0';
  }
  return stringStart;
}

char *strcat(char *dst, const char *src) {
  char *stringStart = dst;
  size_t i = 0, j = 0;
  for (; dst[i] != '\0'; i++) ;
  for (; src[j] != '\0'; i++, j++) {
    dst[i] = src[j];
  }
  dst[i] = '\0';
  return stringStart;
}

int strcmp(const char *s1, const char *s2) {
  int length = strlen(s1) < strlen(s2)?strlen(s1) : strlen(s2);
  for (size_t i =0; i < length; i++) {
    if (s1[i] != s2[i]) 
      return (unsigned char)s1[i] - (unsigned char)s2[i];  
  }
  return (unsigned char)s1[length] - (unsigned char)s2[length];
}

int strncmp(const char *s1, const char *s2, size_t n) {
  if (n == 0) return 0;
  for (size_t i = 0; i < n; i++) {
    if (s1[i] != s2[i]) return (unsigned char)s1[i] - (unsigned char)s2[i];
    if (s1[i] == '\0') return 0;
  }
  return 0;
}

void *memset(void *s, int c, size_t n) {
  unsigned char* ptr =(unsigned char *)s;
  while(n--) {
    *ptr++ = (unsigned char)c;
  }
  return s;
}

void *memmove(void *dst, const void *src, size_t n) {
  if (n == 0) return dst;
  if (dst == NULL || src == NULL) return dst;
  unsigned char* d = (unsigned char*) dst;
  const unsigned char* s = (const unsigned char*) src;
  if (dst == NULL || src == NULL || n == 0) return dst;
  if (d == s) return  dst;
  if (d < s || d >= s + n) {
    for (size_t i = 0; i < n; i++) 
      d[i] = s[i];
  }
  else {
    for (size_t i = n; i > 0; i--)
      d[i-1] = s[i-1];
  }
  return dst;
}

void *memcpy(void *out, const void *in, size_t n) {
  if (in == NULL || out ==NULL) return out;
  unsigned char* d = (unsigned char*) out;
  const unsigned char* s = (const unsigned char*) in;
  for (size_t i = 0; i < n; i++) {
    d[i] = s[i];
  }
  return out;
}

int memcmp(const void *s1, const void *s2, size_t n) {
  if ((s1 == NULL && s2 == NULL) || n==0)
    return 0;
  else if (s1 == NULL) return -1;
  else if (s2 == NULL) return 1;

  const unsigned char* first = (const unsigned char*)s1;
  const unsigned char* second = (const unsigned char*)s2;

  for (size_t i = 0; i < n; i++) {
    if (first[i] != second[i]) 
      return first[i] - second[i];
  }
  return 0;

}

#endif
