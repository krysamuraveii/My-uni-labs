#include <stdio.h>
#include <stdlib.h>
#include "splay.h"
#include <time.h>

int main(){
	clock_t end;
	float t = 0;
	clock_t start;
	TreeNode *root = NULL;
	TreeNode **temp = NULL;
	char option = -1;
	int val = 0;
	int level = 0;
	int count = 0;
	unsigned int key = 0;
	int number = 0;
	unsigned int info = 0;
	char file[256];
	do{
		printf("\n");
		printf("***** MENU *****\n");
		printf("1. Exit\n");
		printf("2. Import elements from a .txt file\n");
		printf("3. Input the element\n");
		printf("4. Traverse the tree(only given number of digits)\n");
		printf("5. Search element by a key\n");
		printf("6. Delete the element by a key\n");
		printf("7. Print the tree\n");
		printf("8. Find the smallest key (bigger than given)\n");
		printf("9. Export .dot file for Graphviz\n");
		printf("\n");
		int input = scanf(" %c", &option);
		if (input == EOF){
			free_tree(root);
			return 0;
		}
		switch(option){
			case '1':
				printf("Exiting...\n");
				free_tree(root);
				return 3;
			case '2':
				printf("Name of file: ");
				if (scanf("%s", file) == EOF){
					free_tree(root);
					return 3;
				}
				if (import_txt(&root, file) == 0){
					printf("imported successfully\n");
				}
				else{
					printf("error\n");
				}
				break;
			case '3':
				printf("Key of element: ");
				if (scanf("%u", &key) == EOF){
					free_tree(root);
					return 3;
				}
				printf("element: ");
				if (scanf("%u", &info) == EOF){
					free_tree(root);
					return 3;
				}
				start = clock();				
				val = tree_insert(&root, key, info);
				end = clock();
				t = (float)(end-start)/CLOCKS_PER_SEC;
				printf("time - %f\n", t);
				if (val == 0){
					printf("inserted successfully\n");
				}
				else{
					printf("Memory error\n");
				}
				break;
			case '4':
				if (root == NULL){
					printf("The tree wasn`t initialised!\n");
					break;
				}
				printf("Enter number of digits: ");
				if (scanf("%d", &number) ==EOF){
					free_tree(root);
					return 3;
				}
				tree_inorder(root, number);
				break;							
			case '5':
				if (root == NULL){
					printf("The tree wasn`t initialised!\n");
					break;
				}
				printf("Key to find: ");
				if (scanf("%u", &key) == EOF){
					free_tree(root);
					return 3;
				}
				number = 0;
				start = clock();				
				temp = tree_search(&root, key, &number);
				end = clock();
				t = (float)(end-start)/CLOCKS_PER_SEC;
				printf("time - %f\n", t);
				if (temp == NULL){
					printf("No such element\n");
				}
				else{
					vector_print(temp, number);
				}
				free(temp);
				break;
			case '6':
				if (root == NULL){
					printf("The tree wasn`t initialised!\n");
					break;
				}
				printf("Key to delete: ");
				if (scanf("%u", &key) == EOF){
					free_tree(root);
					return 3;
				}
				printf("Number of elem to delete: ");
				if (scanf("%d", &number) == EOF){
					free_tree(root);
					return 3;
				}
				start = clock();				
				val = tree_delete(&root, key, number);
				end = clock();
				t = (float)(end-start)/CLOCKS_PER_SEC;
				printf("time - %f\n", t);
				if (val == 0){
					printf("succesfully deleted\n");
				}
				else{
					printf("No key!\n");
				}
				break;								
			case '7':
				if (root == NULL){
					printf("The table wasn`t initialised!\n");
					break;
				}
				level = 0;
				tree_print(root, level);
				break;
			case '8':
				if (root == NULL){
					printf("The tree wasn`t initialised!\n");
					break;
				}
				printf("Input border: ");
				val = input_check(&number);
				if (val == 3){
					free_tree(root);
					return 3;
				}
				while(val != 0){
					printf("input error\n");
					val = input_check(&number);
					if (val == 3){
						free_tree(root);
						return 3;
					}
				}
				count = 0;
				temp = find_smallest(&root, number, &count);
				if (temp == NULL){
					printf("error\n");
				}
				else{
					vector_print(temp, count);
				}
				free(temp);
				break;
			case '9':
				if (root == NULL){
					printf("The tree wasn`t initialised!\n");
					break;
				}
				print_dot(root);
				printf("file tree.dot successfully made\n");
				break;
			default:
				printf("Invalid input\n");
				break;
		}
	}while(option != '0');
	free_tree(root);
	return 0;
}
