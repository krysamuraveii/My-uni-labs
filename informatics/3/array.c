#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include "array.h"


Err array_print(const int *arr, int len){
	if (!len){
		printf("Array is empty\n");
		return ERR_MEM;
	}
	for (int i =0; i < len; i++){
		printf("array[%d] = %d\n", i, arr[i]);
	}
	return ERR_OK;
	
}

int input(int *data){
	int put = 0;
	int num;
	put = scanf("%d", &num);
	if (put == EOF){
		return 3;
	}
	if (put!=1){
		int qwe;
		while(((qwe = getchar()) != '\n') && (qwe != EOF));
		return 1;
	}
	if (num < 0){
		return 1;
	}
	*data = num;
	return 0;
}


Err array_append(int **arr, int *len){
	int *new_arr = realloc(*arr, *len * sizeof(int));
	if (!new_arr){
		printf("Failed to allocate memory!\n");
		return ERR_MEM;
	}
	for (int i = 0; i <*len; i++){
		new_arr[i] = rand() % (25 + 1 - 1) + 1;
	}
	*arr = new_arr;
	return ERR_OK;
}
Err add(int **arr, int *pos, int *len){
	int n, r1 = 0;
	int *new_arr;
	printf("Enter number to add: ");
	r1 = input(&n);
	while (r1 != 0){
		printf("Error! Enter number to add: ");
		r1 = input(&n);	
	}
	int new_len = *len + 1;
	new_arr = realloc(*arr, new_len * sizeof(int));
	if (!new_arr){
		printf("Failed to allocate memory!\n");
		return ERR_MEM;
	}
	if (*pos >= *len){
		new_arr[new_len - 1] = n;
		*arr = new_arr;
		*len = new_len;
		return ERR_OK;
	}
	for (int i = new_len-1; i >= *pos; i--){
		new_arr[i] = new_arr[i-1];
	}
	new_arr[*pos] = n;
	*arr = new_arr;
	*len = new_len;
	return ERR_OK;
}

Err del(int **arr, int *pos, int *len){
	if ((*pos < 0) || (*pos >= *len)){
		printf("There is no such position here\n");
		return ERR_MEM;
	}
	for (int i = *pos;i  < *len-1; i++){
		(*arr)[i] = (*arr)[i+1];
	}
	int new_len = *len - 1;
	int *new_arr = realloc(*arr, new_len * sizeof(int));
	if (!new_arr){
		printf("Failed to allocate memory!\n");
		return ERR_MEM;
	}
	*len = new_len;
	*arr = new_arr;	
	return ERR_OK;
}

Err minmax(int **arr1, int **arr2, int *len1, int *len2){
	if (*len1 == 0 || *len2 == 0){
		printf("One of the arrays is empty\n");
		return ERR_MEM;
	}
	int maxindex, minindex = 0;
	int minlen, maxin, minin, maxid, minid = 0;
	int *newarr1 = realloc(*arr1, *len1 * sizeof(int));
	if (!newarr1){
		printf("Failed to allocate memory!\n");
		return ERR_MEM;
	}
	int *newarr2 = realloc(*arr2, *len2 * sizeof(int));
	if (!newarr2){
		printf("Failed to allocate memory!\n");
		return ERR_MEM;
	}
	maxin = newarr1[0]; 
	minin = newarr1[0];
	maxid = newarr2[0]; 
	minid = newarr2[0];
	if (*len1 <= *len2){
		 minlen = *len1;
	}
	else{
		minlen = *len2;
	}
	int newnum1, newnum2, newnum3, newnum4 = 0;
	for (int i = 1; i < minlen; i++){
		newnum1 = maxin * newarr2[i];
		newnum2 = newarr1[i] * maxid;
		if (newnum2 > newnum1){
			maxin = newarr1[i];
			maxid = newarr2[i];
			maxindex = i;
		}
		newnum3 = minin * newarr2[i];
		newnum4 = newarr1[i] * minid;
		if (newnum4 < newnum3){
			minin = newarr1[i];
			minid = newarr2[i];
			minindex = i;
		}
	}
	del(&newarr1, &maxindex, len1);
	del(&newarr2, &maxindex, len2);
	if (maxindex <= minindex){
		minindex -= 1;
		del(&newarr1, &minindex, len1);
		del(&newarr2, &minindex, len2);
	}
	else{
		del(&newarr1, &minindex, len1);
		del(&newarr2, &minindex, len2);
	}
	int newlen1 = 2;
	for (int i = 0; i < *len1; i++){
		if (minin < maxin){
			if ((minin < newarr1[i]) && (newarr1[i] < maxin)){
				newlen1++;	
			}
		}
		else if (minin > maxin){
			if ((minin > newarr1[i]) && (newarr1[i] > maxin)){
				newlen1++;
			}
		}
	}
	int newlen2 = 0;
	newlen2 = newlen1;
	int *new_arr1 = NULL;
	int *new_arr2 = NULL;
	int *narr1 = realloc(new_arr1, newlen1 * sizeof(int));
	if (!narr1){
		printf("Failed to allocate memory!\n");
		return ERR_MEM;
	}
	narr1[0] = minin;
	narr1[newlen1-1] = maxin;
	int *narr2 = realloc(new_arr2, newlen2 * sizeof(int));
	if (!narr2){
		printf("Failed to allocate memory!\n");
		return ERR_MEM;
	}
	narr2[0] = minid;
	narr2[newlen2-1] = maxid;
	int digit = 1;
	for (int i = 0; i < *len1; i++){
		if (narr1[0] < narr1[newlen1-1]){			
			if ((narr1[0] < newarr1[i]) && (newarr1[i] < narr1[newlen1-1])){
				narr1[digit] = newarr1[i];
				narr2[digit] = newarr2[i];
				digit++;		
			}
		}
		else if (narr1[0] > narr1[newlen1-1]){
			if ((narr1[0] > newarr1[i]) && (newarr1[i] > narr1[newlen1-1])){
				narr1[digit] = newarr1[i];
				narr2[digit] = newarr2[i];
				digit++;		
			}	
		}	
	}
	new_arr1 = narr1;
	new_arr2 = narr2;
	printf("Arrays with smallest and biggest fractions in the end and in the beginning:\n");
	printf("Chisliteli:\n");
	array_print(new_arr1, newlen1);
	printf("\n");
	printf("Znamenateli:\n");
	array_print(new_arr2, newlen2);
	printf("\n");
	free(new_arr2);
	free(new_arr1);
	*arr1 = newarr1;
	*arr2 = newarr2;
	return ERR_OK;		
}
