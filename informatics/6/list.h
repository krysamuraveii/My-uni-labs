#ifndef LIST_H
#define LIST_H

#include <stddef.h> 

typedef struct item {
	char data;
	struct item *next;
}item;
typedef struct list {
	item *head;
	item *tail;
}list;

item *list_insert(list *listik, item *ptr, item *ptr_prev, char data);
int list_push_back(list *listik, char data);
void print_list(list *listik);
void list_free(list *listik);
int input(int *data);
int size(list *listik);
#endif
