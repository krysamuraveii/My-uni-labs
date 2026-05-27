#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include "list.h"

item *list_insert(list *listik, item *ptr, item *ptr_prev, char data){
	item *new = (item *) malloc(sizeof(item));
	if (!new){
		return NULL;
	}
	new->data = data;
	new->next = ptr;
	if (ptr_prev){
		ptr_prev->next = new;
	}
	else{
		listik->head = new;
	}
	if (!ptr){
		listik->tail = new;
	}
	return ptr_prev;
}

int list_push_back(list *listik, char data){
	item *ptr = (item *) malloc(sizeof(item));
	if (!ptr){
		return 1;
	}
	ptr->data = data;
	ptr->next = NULL;
	if (!listik->head){
		listik->head = ptr;
		listik->tail = ptr;
	}
	else{
		listik->tail->next = ptr;
		listik->tail = ptr;
	}
	return 0;
}
void print_list(list *listik){
	item *curr = listik->head;
	printf("'");
	while (curr){
		printf("%c", curr->data);
		curr = curr->next;
	}
	printf("'");
}

void list_free(list *listik){
	item *curr = listik->head;
	while(curr){
		item *curr1 = curr;
		curr = curr->next;
		free(curr1);
	}
	free(listik);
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
		while(((qwe = getchar()) != '\n') && qwe != EOF);
		return 1;
	}
	if (num <= 0){
		return 1;
	}
	*data = num;
	return 0;
}
int size(list *listik){
	item *curr = listik->head;
	int count = 0;
	while(curr){
		if (!isspace(curr->data)){
			count++;
		}
		curr = curr->next;
	}
	return count;
}
