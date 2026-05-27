#ifndef ARRAY_H
#define ARRAY_H

typedef enum Err {
	ERR_OK = 0,
	ERR_MEM = -1,
} Err;

int input(int *number);
Err array_print(const int *arr, int len);
Err minmax(int** arr1, int** arr2, int* len1, int* len2);
Err array_append(int **arr, int *len);
Err del(int **arr, int *pos, int *len);
Err add(int **arr, int *pos, int *len);

#endif
