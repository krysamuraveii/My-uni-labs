#include <stdio.h>
#include <stdlib.h>
#include "table.h"

int main(){
	int tsize = 0;
	Table *table = NULL;
	char option = -1;
	int val = 0;
	int key = 0;
	int release = 0;
	int info = 0;
	char file[256];
	do{
		printf("\n");
		printf("***** MENU *****\n");
		printf("0. Exit\n");
		printf("1. Initialise the table(unless you import from txt)\n");
		printf("2. Import elements from a .txt file(can`t do if you`ve already initialised the table)\n");
		printf("3. Input the element\n");
		printf("4. Search all releases of key\n");
		printf("5. Search some specific release of a key\n");
		printf("6. Delete all releases of a key\n");
		printf("7. Delete some specific release of a key\n");
		printf("8. Print the table\n");
		printf("\n");
		int input = scanf(" %c", &option);
		if (input == EOF){
			free_struct(table);
			return 0;
		}
		switch(option){
			case '0':
				printf("Exiting...\n");
				break;
			case '1':
				if (table != NULL){
					printf("Oops! The table has already been initialised! You can start working :)\n");
					break;
				}
				printf("Input size of the table: ");
				val = input_check(&tsize);
				if (val == 3){
					return 3;
				}
				while(val != 0){
					printf("error\n");
					val = input_check(&tsize);
					if (val == 3){
						return 3;
					}
				}
				if(init_table(&table, tsize) == 1){
					printf("memory error\n");
					return 1;
				}
				break;
			case '2':
				if (table != NULL){
					printf("Oops! The table has already been initialised!vYou can start working ^_^\n");
					break;
				}

				printf("Name of file: ");
				if (scanf("%s", file) == EOF){
					free_struct(table);
					return 3;
				}
				if (input_txt(&table, file) == 0){
					printf("imported successfully\n");
				}
				else{
					printf("error\n");
				}
				break;
			case '3':
				printf("Key of element: ");
				val = input_check(&key);
				if (val == 3){
					free_struct(table);
					return 3;
				}
				while(val != 0){
					printf("error\n");
					val = input_check(&key);
					if (val == 3){
						free_struct(table);
						return 3;
					}
				}
				printf("element: ");
				val = input_check(&info);
				if (val == 3){
					free_struct(table);
					return 3;
				}
				while(val != 0){
					printf("error\n");
					val = input_check(&info);
					if (val == 3){
						free_struct(table);
						return 3;
					}
				}
				if (insert(table, key, info) == 0){
					printf("inserted successfully\n");
				}
				else{
					printf("error\n");
				}
				break;
			case '4':
				printf("Key to find: ");
				val = input_check(&key);
				if (val == 3){
					free_struct(table);
					return 3;
				}
				while(val != 0){
					printf("error\n");
					val = input_check(&key);
					if (val == 3){
						free_struct(table);
						return 3;
					}
				}
				Table *releases = find_releases(table, key);
				if (releases == NULL){
					printf("error\n");
					break;
				}
				else{
					print(releases);
					free_struct(releases);
					break;
				}								
			case '5':
				printf("Key to find: ");
				val = input_check(&key);
				if (val == 3){
					free_struct(table);
					return 3;
				}
				while(val != 0){
					printf("error\n");
					val = input_check(&key);
					if (val == 3){
						free_struct(table);
						return 3;
					}
				}
				printf("Release to find: ");
				val = input_check(&release);
				if (val == 3){
					free_struct(table);
					return 3;
				}
				while(val != 0){
					printf("error\n");
					val = input_check(&release);
					if (val == 3){
						free_struct(table);
						return 3;
					}
				}
				Table * temp = find_one_release(table, key, release);
				if (temp == NULL){
					printf("error\n");
					break;
				}
				else{
					print(temp);
					free_struct(temp);
					break;
				}
			case '6':
				printf("Key to delete: ");
				val = input_check(&key);
				if (val == 3){
					free_struct(table);
					return 3;
				}
				while(val != 0){
					printf("error\n");
					val = input_check(&key);
					if (val == 3){
						free_struct(table);
						return 3;
					}
				}
				if (delete_releases(table, key) == 0){
					printf("succesfully deleted\n");
				}
				else{
					printf("error!");
				}
				break;
								
			case '7':
				printf("Key to delete: ");
				val = input_check(&key);
				if (val == 3){
					free_struct(table);
					return 3;
				}
				while(val != 0){
					printf("error\n");
					val = input_check(&key);
					if (val == 3){
						free_struct(table);
						return 3;
					}
				}
				printf("Release to delete: ");
				val = input_check(&release);
				if (val == 3){
					free_struct(table);
					return 3;
				}
				while(val != 0){
					printf("error\n");
					val = input_check(&release);
					if (val == 3){
						free_struct(table);
						return 3;
					}
				}
				if (delete_one_release(table, key, release) == 0){
					printf("succesfully deleted\n");
				}
				else{
					printf("error!");
				}
				break;
			case '8':
				print(table);
				break;
			default:
				printf("Invalid input\n");
				break;
		}
	}while(option != '0');
	free_struct(table);
	return 0;
}
