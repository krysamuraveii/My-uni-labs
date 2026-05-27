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
	(*ma)->len_matrix = len;
	(*ma)->lines = calloc(len, sizeof(Line));
	if (!(*ma)->lines){
		printf("memory error\n");
		free(*ma);
		*ma = NULL;
		return 1;
	}
	for (int i = 0;  i < len; i++){
		int line_len = 0;
		int input_check = 0;
		printf("Input length of line %d: ", i+1);
		input_check = check_int(&line_len);
			if (input_check == 3){
				free_matrix(*ma);				
				return 3;
			}
			while(input_check != 0){
				printf("Input length of the line %d: ", i+1);
				input_check = check_int(&line_len);
				if (input_check == 3){
					free_matrix(*ma);
					return 3;
				}
			}
		Line *curr = &((*ma)->lines[i]);
		curr->len = line_len;
		curr->elems = calloc(line_len, sizeof(double));
		if (!curr->elems){
			printf("memory error\n");
			for (int k = 0; k <i; k++){
				free((*ma)->lines[k].elems);
			}
			free((*ma)->lines);
			free(*ma);
			return 1;
		}
		for (int j = 0; j < line_len; j++){
			input_check = 0;
			printf("input element %d: ", j+1);
			input_check = check_double(&curr->elems[j]);
			if (input_check == 3){
				free_matrix(*ma);
				*ma = NULL;
				return 3;
			}
			while(input_check != 0){
				printf("Input element %d: ", j+1);
				input_check = check_double(&curr->elems[j]);
				if (input_check == 3){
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
	int len = m->len_matrix;
	for (int i = 0; i < len; i++){
		free(m->lines[i].elems);
	}
	free(m->lines);
	free(m);
}

void print_matrix(Matrix *m){
	int len = m->len_matrix;
	for (int i = 0; i < len; i++){
		int len_line = m->lines[i].len;
		for (int j = 0; j < len_line; j++){
			printf("%lf ", m->lines[i].elems[j]);
		}
		printf("\n");
	}	
}

int diff(Line curr){
	int len = curr.len;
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
			if (temp[j] == curr.elems[i]){
				flag = 1;
			}
		}
		if (!flag){
			temp[curr_len++] = curr.elems[i];
		}
	}
	free(temp);
	return curr_len;
}

int vector(Matrix *m){
	int len = m->len_matrix;
	Line *curr = m->lines;
	int diff_elem;
	int *vect = malloc(len * sizeof(int));
	if (!vect){
		printf("memory error\n");
		return 1;
	}
	for (int i = 0; i < len; i++){
		Line curr_line = curr[i];
		diff_elem = diff(curr_line);
		if (diff_elem == -1){
			return 1;
		}
		vect[i] = diff_elem;
	}
	for (int j = 0; j < len; j++){
		printf("Different elements of line %d: %d\n", j+1, vect[j]);
	}
	free(vect);
	return 0;
}

int check_int(int *data){
	int res = scanf("%d", data);
	if (res == EOF){
		return 3;
	}
	if ((res != 1) || (*data <= 0)){
		printf("error\n");
		scanf("%*[^\n]");
		scanf("%*c");
		return 1;
	}
	return 0;
}

int check_double(double *data){
	int res = scanf("%lf", data);
	if (res == EOF){
		return 3;
	}
	if (res != 1){
		printf("error\n");
		scanf("%*[^\n]");
		scanf("%*c");
		return 1;
	}
	return 0;	
}
