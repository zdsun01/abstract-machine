#include <stdarg.h>
#include <unistd.h>
#include <klib.h>

// 辅助函数：输出单个字符
void my_putchar(char c) {
    putch(c);
}

// 辅助函数：输出字符串
void my_putstr(const char *str) {
    if (str == NULL) {
        my_putstr("(null)");
        return;
    }
    while (*str) {
        my_putchar(*str);
        str++;
    }
}

// 辅助函数：将整数转换为字符串并输出
void my_putnbr(int n) {
    if (n == -2147483648) {
        my_putstr("-2147483648");
        return;
    }
    if (n < 0) {
        my_putchar('-');
        n = -n;
    }
    if (n >= 10) {
        my_putnbr(n / 10);
    }
    my_putchar(n % 10 + '0');
}

// 辅助函数：将无符号整数转换为字符串并输出
void my_putnbr_unsigned(unsigned int n) {
    if (n >= 10) {
        my_putnbr_unsigned(n / 10);
    }
    my_putchar(n % 10 + '0');
}

// 辅助函数：将数字转换为十六进制并输出
void my_putnbr_hex(unsigned int n, int uppercase) {
    char *hex_digits = uppercase ? "0123456789ABCDEF" : "0123456789abcdef";
    
    if (n >= 16) {
        my_putnbr_hex(n / 16, uppercase);
    }
    my_putchar(hex_digits[n % 16]);
}

// 辅助函数：将指针地址转换为十六进制并输出
void my_putptr(void *ptr) {
    unsigned long addr = (unsigned long)ptr;
    char *hex_digits = "0123456789abcdef";
    char buffer[20];
    int i = 0;
    
    if (ptr == NULL) {
        my_putstr("(nil)");
        return;
    }
    
    my_putstr("0x");
    
    if (addr == 0) {
        my_putchar('0');
        return;
    }
    
    // 转换为十六进制字符串
    while (addr > 0) {
        buffer[i++] = hex_digits[addr % 16];
        addr /= 16;
    }
    
    // 反向输出
    while (i > 0) {
        my_putchar(buffer[--i]);
    }
}
