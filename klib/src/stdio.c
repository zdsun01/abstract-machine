#include <am.h>
#include <klib.h>
#include <klib-macros.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdbool.h>

#if !defined(__ISA_NATIVE__) || defined(__NATIVE_USE_KLIB__)

void number2string(int num, char str[]) {
  bool negativeFlag = false;
  int i = 0;
  if (num < 0) {
    num = -num;
    negativeFlag = true;
  }
  do {
    str[i] = num % 10 + '0';
    i++;
  } while((num /= 10) > 0);
  if (negativeFlag) {
    str[i] = '-';
    i++;
  }
  str[i] = '\0';
  int j = 0;
  char temp; 
  for(i = i -1; j < i; j++, i--) {
    temp = str[j];
    str[j] = str[i];
    str[i] = temp;
  }
}

int printf(const char *format, ...) {
  va_list args;
    int count = 0;
    
    va_start(args, format);
    
    while (*format) {
        if (*format == '%' && *(format + 1)) {
            format++; // 跳过 '%'
            
            switch (*format) {
                case 'c': {
                    char c = va_arg(args, int);
                    my_putchar(c);
                    count++;
                    break;
                }
                case 's': {
                    char *str = va_arg(args, char*);
                    my_putstr(str);
                    if (str != NULL) {
                        count += strlen(str);
                    } else {
                        count += 6; // "(null)"的长度
                    }
                    break;
                }
                case 'd':
                case 'i': {
                    int num = va_arg(args, int);
                    my_putnbr(num);
                    // 计算数字的位数
                    int temp = num;
                    if (temp == 0) count++;
                    if (temp < 0) {
                        count++;
                        temp = -temp;
                    }
                    while (temp > 0) {
                        count++;
                        temp /= 10;
                    }
                    break;
                }
                case 'u': {
                    unsigned int num = va_arg(args, unsigned int);
                    my_putnbr_unsigned(num);
                    // 计算数字的位数
                    unsigned int temp = num;
                    if (temp == 0) count++;
                    while (temp > 0) {
                        count++;
                        temp /= 10;
                    }
                    break;
                }
                case 'x': {
                    unsigned int num = va_arg(args, unsigned int);
                    my_putnbr_hex(num, 0);
                    // 计算十六进制数字的位数
                    unsigned int temp = num;
                    if (temp == 0) count++;
                    while (temp > 0) {
                        count++;
                        temp /= 16;
                    }
                    break;
                }
                case 'X': {
                    unsigned int num = va_arg(args, unsigned int);
                    my_putnbr_hex(num, 1);
                    // 计算十六进制数字的位数
                    unsigned int temp = num;
                    if (temp == 0) count++;
                    while (temp > 0) {
                        count++;
                        temp /= 16;
                    }
                    break;
                }
                case 'p': {
                    void *ptr = va_arg(args, void*);
                    my_putptr(ptr);
                    if (ptr == NULL) {
                        count += 5; // "(nil)"的长度
                    } else {
                        count += 2; // "0x"的长度
                        unsigned long addr = (unsigned long)ptr;
                        if (addr == 0) count++;
                        while (addr > 0) {
                            count++;
                            addr /= 16;
                        }
                    }
                    break;
                }
                case '%': {
                    my_putchar('%');
                    count++;
                    break;
                }
                default: {
                    // 未知格式符，原样输出
                    my_putchar('%');
                    my_putchar(*format);
                    count += 2;
                    break;
                }
            }
        } else {
            my_putchar(*format);
            count++;
        }
        format++;
    }
    
    va_end(args);
    return count;
}

int vsprintf(char *out, const char *fmt, va_list ap) {
  panic("Not implemented");
}

int sprintf(char *out, const char *fmt, ...) {
  va_list arguments;
  va_start(arguments, fmt);  //从fmt开始
  char *outPointer = out;
  const char *fmtPointer = fmt;
  while (*fmtPointer) {
    if (*fmtPointer != '%') {
      *outPointer++ = *fmtPointer++;
      continue;
    }
    fmtPointer++;
    switch (*fmtPointer) {
      case 's': {
        char *s = va_arg(arguments, char*);
        strcpy(outPointer, s);
        outPointer += strlen(s);
        break;
      }
      case 'd': {
        int number = va_arg(arguments, int);
        char numberString[15];
        number2string(number, numberString);
        strcpy(outPointer, numberString);
        outPointer += strlen(numberString);
        break;
      }
      case 'c': {
        char c = (char)va_arg(arguments, int);
        *outPointer++ = c;
        break;
      }
      default: {*outPointer++ = '%'; *outPointer++ = *fmtPointer; break;}
    }
    fmtPointer++;
  }
  *outPointer = '\0';
  va_end(arguments);
  return outPointer - out;
}

int snprintf(char *out, size_t n, const char *fmt, ...) {
  panic("Not implemented");
}

int vsnprintf(char *out, size_t n, const char *fmt, va_list ap) {
  panic("Not implemented");
}

#endif
