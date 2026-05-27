#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "array.h"

int main(){
	srand(time(NULL));
	int *data1 = NULL;
	int *data2 = NULL;
	int len1, len2, pos, val = 0;
	char option = -1;
	do{
		printf("\n");
		printf("***** MENU *****\n");
		printf("0. Exit\n");
		printf("1. Append array A and B\n");
		printf("2. Print array A and B\n");
		printf("3. Add new element to an array A\n");
		printf("4. Add new element to an array B\n");
		printf("5. Remove an element from the array A\n");
		printf("6. Remove an element from the array B\n");
		printf("7. Find the smallest and the biggest fraction\n");
		printf("\n");
		int r = scanf(" %c", &option);
		if (r == EOF){
			free(data1);
			free(data2);
			return 0;
		}
		switch (option){
		case '0':
			printf("Exiting...\n");
			break;
		case '1':
			printf("Write the length of A: \n");
			val = input(&len1);
			if (val == 3){
				return 3;
			}
			while (val!=0){
				printf("error\n");
				val = input(&len1);
				if (val == 3){
					return 3;
				}
			}
			printf("Write the length of B: \n");
			val = input(&len2);
			if (val == 3){
				return 3;
			}
			while (val!=0){
				printf("error\n");
				val = input(&len2);
				if (val == 3){
					return 3;
				}
			}
			array_append(&data1, &len1);
			array_append(&data2, &len2);
			array_print(data1, len1);
			printf("\n");
			array_print(data2, len2);
			break;
		case '2':
			array_print(data1, len1);
			printf("\n");
			array_print(data2, len2);
			break;
		case '3':
			pos = 0;
			printf("Write the position: \n");
			val = input(&pos);
			if (val == 3){
				return 3;
			}
			while (val!=0){
				printf("error\n");
				val = input(&pos);
				if (val == 3){
					return 3;
				}
			}
			add(&data1, &pos, &len1);
			array_print(data1, len1);
			break;
		case '4':
			pos = 0;
			printf("Write the position: \n");
			val = input(&pos);
			if (val == 3){
				return 3;
			}
			while (val!=0){
				printf("error\n");
				val = input(&pos);
				if (val == 3){
					return 3;
				}
			}
			add(&data2, &pos, &len2);
			array_print(data2, len2);
			break;
		case '5':
			pos = 0;
			printf("Write the position: \n");
			val = input(&pos);
			if (val == 3){
				return 3;
			}
			while (val!=0){
				printf("error\n");
				val = input(&pos);
				if (val == 3){
					return 3;
				}
			}
			del(&data1, &pos, &len1);
			array_print(data1, len1);
			break;
		case '6':
			pos = 0;
			printf("Write the position: \n");
			val = input(&pos);
			if (val == 3){
				return 3;
			}
			while (val!=0){
				printf("error\n");
				val = input(&pos);
				if (val == 3){
					return 3;
				}
			}
			del(&data2, &pos, &len2);
			array_print(data2, len2);
			break;
		case '7':
			minmax(&data1, &data2, &len1, &len2);
			printf("Array A:\n");			
			array_print(data1, len1);
			printf("\n");
			printf("Array B:\n");
			array_print(data2, len2);
			break;
		default:
			printf("Wrong input!\n");
			break;
		}
	} while (option != '0');
	free(data1);
	free(data2);
	return 0;
}
