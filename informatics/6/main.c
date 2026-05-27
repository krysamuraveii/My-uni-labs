#include <stdio.h>
#include <stdlib.h>
#include "list.h"
#include <ctype.h>


int process(list *listik);


int main(){
	char c;
	while(1){
		list *listik = (list *)calloc(1, sizeof(list));
		if (!listik){
			printf("Failed to allocate the memory\n");
			return 1;
		}	
		printf(">");
		int flag = -1;
		while ((c = getchar()) != EOF){
			if (c == '\n'){
				break;
			}
			else if (isspace(c) && (flag == 0)){
				if (list_push_back(listik, c) == 1){
					printf("Error\n");
					list_free(listik);
					return 1;
				}
				flag = 1;
			}
			else if(!isspace(c)){
				if(list_push_back(listik, c) == 1){
					printf("Error\n");
					list_free(listik);
					return 1;
				}
				flag = 0;
			}
		}
		if (c == EOF){
			list_free(listik);
			break;
		}
		if (size(listik) == 0){
			printf("The list is empty!\n");
			list_free(listik);
			continue;
		}
		printf("List before task:\n");
		print_list(listik);
		printf("\n");
		if (process(listik) != 0){
			printf("Finishing...\n");
			list_free(listik);
			return 3;
		}
		printf("List after task:\n");
		print_list(listik);
		printf("\n");
		list_free(listik);
	}	
	return 0;
}
int process(list *listik){
	if (!listik){
		return 1;
	}
	char space = ' ';
	item *ptr = listik->head;
	item *ptr_prev = NULL;
	int num = 0;
	int val;
	printf("Write max length of the word: ");
	val = input(&num);
	if (val == 3){
		return 3;
	}
	while (val != 0){
		printf("error\n");
		val = input(&num);
		if (val == 3){
			return 3;
		}
	}
	getchar();
	printf("\n");
	int count = 0;
	while (ptr){
		if (!isspace(ptr->data)){
			count++;
			if (count<=num){
				ptr_prev = ptr;
				ptr = ptr->next;
				continue;
			}
			else {
				count = 0;
				ptr_prev = list_insert(listik, ptr, ptr_prev, space);
				if (!ptr_prev){
					return 1;
				}
				ptr = ptr_prev ->next;
				ptr_prev = ptr;
				ptr = ptr->next;
				continue;
			}
		}
		else{
			count = 0;
			ptr_prev = ptr;
			ptr = ptr->next;
		}
	}
	return 0;
}
