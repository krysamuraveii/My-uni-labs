#ifndef SORT_H
#define SORT_H
#include <stddef.h>

typedef struct Voter {
	char *fio;
	char number[8];
	int age;
} Voter;

void insertion(Voter *list, int len, int (*comp)(const void *, const void *));
void shaker(Voter *list, int len, int (*comp)(const void *, const void *));
void free_struct(Voter *list, int len);
int comp_fio(const void *fio1, const void *fio2);
int reverse_comp_fio(const void *fio1, const void *fio2);
int comp_number(const void *num1, const void  *num2);
int reverse_comp_number(const void *num1, const void *num2);
int comp_age(const void *age1, const void *age2);
int reverse_comp_age(const void *age1, const void *age2);
int input_console(Voter **list, int *len);
int input_bin(Voter **list, int *len, char *name);
int input_txt(Voter **list, int *len, char *name);
int output_console(Voter *list, int len);
int output_bin(Voter *list, int len, char *name);
int output_txt(Voter *list, int len, char *name);

#endif
