#include <stdio.h>
#include <stdlib.h>
#include "matrix.h"

int main(){
	Matrix *m = NULL;
	int val = input_matrix(&m);
	if (val == 3){
		printf("Finishing..\n");
		return 1;
	}
	else if (val == 1){
		return 1;
	}
	print_matrix(m);
	if (vector(m) == 1){
		return 1;
	}
	free_matrix(m);
	return 0;
}
