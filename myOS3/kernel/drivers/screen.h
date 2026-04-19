// kernel/string.h
#ifndef STRING_H
#define STRING_H

// String function declarations
int strlen(const char* str);
int strcmp(const char* a, const char* b);
int strncmp(const char* s1, const char* s2, int n);
void strcpy(char* dest, const char* src);
void strncpy(char* dest, const char* src, int n);
void strcat(char* dest, const char* src);
char* strchr(const char* str, int c);
char* strstr(const char* haystack, const char* needle);

#endif