// kernel/string.c - String utilities
// #include "string.h"

// int strlen(const char* str) {
//     int len = 0;
//     while (str[len]) len++;
//     return len;
// }

// int strcmp(const char* a, const char* b) {
//     while (*a && *a == *b) {
//         a++; b++;
//     }
//     return *a - *b;
// }

// int strncmp(const char* s1, const char* s2, int n) {
//     for (int i = 0; i < n; i++) {
//         if (s1[i] != s2[i]) {
//             return s1[i] - s2[i];
//         }
//         if (s1[i] == 0) {
//             return 0;
//         }
//     }
//     return 0;
// }

// void strcpy(char* dest, const char* src) {
//     while (*src) *dest++ = *src++;
//     *dest = 0;
// }

// void strcat(char* dest, const char* src) {
//     while (*dest) dest++;
//     while (*src) *dest++ = *src++;
//     *dest = 0;
// }

// kernel/string.c - Complete String Utilities
#include "string.h"

int strlen(const char* str) {
    int len = 0;
    while (str[len]) len++;
    return len;
}

int strcmp(const char* a, const char* b) {
    while (*a && *a == *b) {
        a++; b++;
    }
    return *a - *b;
}

int strncmp(const char* s1, const char* s2, int n) {
    for (int i = 0; i < n; i++) {
        if (s1[i] != s2[i]) {
            return s1[i] - s2[i];
        }
        if (s1[i] == 0) {
            return 0;
        }
    }
    return 0;
}

void strcpy(char* dest, const char* src) {
    while (*src) *dest++ = *src++;
    *dest = 0;
}

void strncpy(char* dest, const char* src, int n) {
    int i = 0;
    while (i < n && src[i]) {
        dest[i] = src[i];
        i++;
    }
    if (i < n) dest[i] = 0;
}

void strcat(char* dest, const char* src) {
    while (*dest) dest++;
    while (*src) *dest++ = *src++;
    *dest = 0;
}

char* strchr(const char* str, int c) {
    while (*str) {
        if (*str == c) return (char*)str;
        str++;
    }
    return 0;
}

char* strstr(const char* haystack, const char* needle) {
    if (!*needle) return (char*)haystack;
    
    for (int i = 0; haystack[i]; i++) {
        int j = 0;
        while (needle[j] && haystack[i + j] == needle[j]) {
            j++;
        }
        if (!needle[j]) return (char*)(haystack + i);
    }
    return 0;
}