#include <stdio.h>
#include <stdlib.h>
#include "matrix.h"

int input_matrix(Matrix **ma){
	int len = 0;
	int val = 0;
	printf("Input length of the matrix: ");
	val = check_int(&len);
	if (val == 3){
		return 3;
	}
	while(val != 0){
		printf("Input length of the matrix: ");
		val = check_int(&len);
		if (val == 3){
			return 3;
		}
	}
	*ma = calloc(1, sizeof(Matrix));
	if (!(*ma)){
		printf("memory error\n");
		*ma = NULL;
		return 1;
	}
	(*ma)->lines = len;
	(*ma)->matr = calloc(len, sizeof(Line));
	if (!(*ma)->matr){
		printf("memory error\n");
		free(*ma);
		*ma = NULL;
		return 1;
	}
	for (int i = 0;  i < len; i++){
		int str_len = 0;
		int qwe = 0;
		printf("Input length of line %d: ", i+1);
		qwe = check_int(&str_len);
			if (qwe == 3){
				free_matrix(*ma);				
				return 3;
			}
			while(qwe != 0){
				printf("Input length of the line %d: ", i+1);
				qwe = check_int(&str_len);
				if (qwe == 3){
					free_matrix(*ma);
					return 3;
				}
			}
		Line *curr = &((*ma)->matr[i]);
		curr->n = str_len;
		curr->a = calloc(str_len, sizeof(double));
		if (!curr->a){
			printf("memory error\n");
			for (int k = 0; k <i; k++){
				free((*ma)->matr[k].a);
			}
			free((*ma)->matr);
			free(*ma);
			return 1;
		}
		for (int j = 0; j <str_len; j++){
			int zxc = 0;
			printf("input element %d: ", j+1);
			zxc = check_double(&curr->a[j]);
			if (zxc == 3){
				free_matrix(*ma);
				*ma = NULL;
				return 3;
			}
			while(zxc != 0){
				printf("Input element %d: ", j+1);
				zxc = check_double(&curr->a[j]);
				if (zxc == 3){
					free_matrix(*ma);
					*ma = NULL;
					return 3;
 				}
			}
		}
	}
	return 0;
}

void free_matrix(Matrix *m){
	if (m == NULL) return;
	int len = m->lines;
	for (int i = 0; i < len; i++){
		free(m->matr[i].a);
	}
	free(m->matr);
	free(m);
}

void print_matrix(Matrix *m){
	int len = m->lines;
	for (int i = 0; i < len; i++){
		int str = m->matr[i].n;
		for (int j = 0; j < str; j++){
			printf("%lf ", m->matr[i].a[j]);
		}
		printf("\n");
	}	
}

int diff(Line curr){
	int len = curr.n;
	int curr_len = 0;
	int flag = 0;
	double *temp = malloc(len * sizeof(double));
	if (!temp){
		printf("memory error\n");
		return -1;
	}
	for (int i = 0; i < len; i++){
		flag = 0;
		for (int j = 0; j < curr_len; j++){
			if (temp[j] == curr.a[i]){
				flag = 1;
			}
		}
		if (!flag){
			temp[curr_len++] = curr.a[i];
		}
	}
	free(temp);
	return curr_len;
}

int vector(Matrix *m){
	int len = m->lines;
	Line *curr = m->matr;
	int qwe;
	int *vect = malloc(len * sizeof(int));
	if (!vect){
		printf("memory error\n");
		return 1;
	}
	for (int i = 0; i < len; i++){
		Line curr_line = curr[i];
		qwe = diff(curr_line);
		if (qwe == -1){
			return 1;
		}
		vect[i] = qwe;
	}
	for (int j = 0; j < len; j++){
		printf("Different elements of line %d: %d\n", j+1, vect[j]);
	}
	free(vect);
	return 0;
}

int check_int(int *data){
	int num;
	int res = scanf("%d", &num);
	if (res == EOF){
		return 3;
	}
	if (res != 1){
		printf("error\n");
		int qwe;
		while(((qwe = getchar()) != '\n') && (qwe != EOF));
		return 1;
	}
	if (num <= 0){
		printf("error\n");
		return 2;
	}
	*data = num;
	return 0;
}

int check_double(double *data){
	double num;
	int res = scanf("%lf", &num);
	if (res == EOF){
		return 3;
	}
	if (res != 1){
		printf("error\n");
		int qwe;
		while(((qwe = getchar()) != '\n') && (qwe != EOF));
		return 1;
	}
	if (num <= 0){
		printf("error\n");
		return 2;
	}
	*data = num;
	return 0;	
}
