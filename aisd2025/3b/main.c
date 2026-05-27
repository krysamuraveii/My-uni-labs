#include <stdio.h>
#include <stdlib.h>
#include "hash.h"

int main(){
	int tsize = 0;
	Table *table = NULL;
	char option = -1;
	int val = 0;
	char key[256];
	int release = 0;
	int found_count = 0;
	char info[256];
	char file[256];
	do{
		printf("\n");
		printf("***** MENU *****\n");
		printf("0. Exit\n");
		printf("1. Initialise the table(unless you import from bin)\n");
		printf("2. Import elements from a .bin file(can`t do if you`ve already initialised the table)\n");
		printf("3. Input the element\n");
		printf("4. Search all releases of key\n");
		printf("5. Search some specific release of a key\n");
		printf("6. Delete all releases of a key\n");
		printf("7. Print the table\n");
		printf("8. Export the table to a .bin file\n");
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
					printf("Oops! The table has already been initialised! You can start working ^_^\n");
					break;
				}
				printf("Name of file: ");
				if (scanf("%s", file) == EOF){
					free_struct(table);
					return 3;
				}
				if (import_bin(&table, file) == 0){
					printf("imported successfully\n");
				}
				else{
					printf("error\n");
				}
				break;
			case '3':
				if (table == NULL){
					printf("The table wasn`t initialised!\n");
					break;
				}
				printf("Key of element: ");
				if (scanf("%s", key) == EOF){
					free_struct(table);
					return 3;
				}
				printf("element: ");
				if (scanf("%s", info) == EOF){
					free_struct(table);
					return 3;
				}
				val = insert(table, key, info);
				if (val == 0){
					printf("inserted successfully\n");
				}
				else if (val == 1){
					printf("The table is full\n");
				}
				else if(val == 2){
					printf("Collision. Element wasn`t inserted\n");
				}
				break;
			case '4':
				if (table == NULL){
					printf("The table wasn`t initialised!\n");
					break;
				}
				printf("Key to find: ");
				if (scanf("%s", key) == EOF){
					free_struct(table);
					return 3;
				}
				Keyspace *releases = search(table, key, &found_count);
				if (releases == NULL){
					printf("The key is not here\n");
					break;
				}
				else{
					print_found(releases, found_count);
					free_found(releases, found_count);
					break;
				}								
			case '5':
				if (table == NULL){
					printf("The table wasn`t initialised!\n");
					break;
				}
				printf("Key to find: ");
				if (scanf("%s", key) == EOF){
					free_struct(table);
					return 3;
				}
				printf("Release to find: ");
				val = input_check(&release);
				if (val == 3){
					free_struct(table);
					return 3;
				}
				while(val != 0){
					printf("input error\n");
					val = input_check(&release);
					if (val == 3){
						free_struct(table);
						return 3;
					}
				}
				Keyspace  *temp = search_one_release(table, key, release);
				if (temp == NULL){
					printf("The key or release is not here\n");
					break;
				}
				else{
					print_found(temp, 1);
					free_found(temp, 1);
					break;
				}
			case '6':
				if (table == NULL){
					printf("The table wasn`t initialised!\n");
					break;
				}
				printf("Key to delete: ");
				if (scanf("%s", key) == EOF){
					free_struct(table);
					return 3;
				}
				if (delete_all_releases(table, key) == 0){
					printf("succesfully deleted\n");
				}
				else{
					printf("No key!\n");
				}
				break;								
			case '7':
				if (table == NULL){
					printf("The table wasn`t initialised!\n");
					break;
				}
				print_table(table);
				break;
			case '8':
				if (table == NULL){
					printf("The table wasn`t initialised!\n");
					break;
				}
				printf("Name of file: ");
				if (scanf("%s", file) == EOF){
					free_struct(table);
					return 3;
				}
				if (export_bin(table, file) == 0){
					printf("exported successfully\n");
				}
				else{
					printf("error\n");
				}
				break;
			default:
				printf("Invalid input\n");
				break;
		}
	}while(option != '0');
	free_struct(table);
	return 0;
}
