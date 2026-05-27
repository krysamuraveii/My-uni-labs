#ifndef MATRIX_H
#define MATRIX_H

#include <stddef.h>

typedef struct Line {
	int n;
	double *a;
}Line;
typedef struct Matrix{
	int lines;
	Line *matr;
}Matrix;

int input_matrix(Matrix **ma);
void free_matrix(Matrix *m);
int diff(Line curr);
int vector(Matrix *m);
void print_matrix(Matrix *m);
int check_int(int *data);
int check_double(double *data);

#endif
