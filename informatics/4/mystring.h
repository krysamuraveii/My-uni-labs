#ifndef MYSTRING_H
#define MYSTRING_H

#include <stddef.h>

size_t mystrlen(const char *s);
char *mystrtok(char *dst, const char *delim);
char *mystrcat(char *dst, const char *src);
char *get_str();
char *mystrchr(const char *s, int c);
void *mymemcpy(char *dest, const char *src, int n);
char *mystrdup(const char *str);

#endif
