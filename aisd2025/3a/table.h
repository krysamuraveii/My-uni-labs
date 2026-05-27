#ifndef TABLE_H
#define TABLE_H

#include <stddef.h>

typedef struct Node{
	int release;
	int info;
	struct Node *next;
}Node;

typedef struct KeySpace{
	int key;
	Node *node;
}KeySpace;

typedef struct Table{
	int size;
	int count;
	KeySpace *table;
}Table;

void free_struct(Table *table);
int input_check(int *data);
void print(Table *table);
int init_table(Table **table, int tsize);
int input_txt(Table **table, char *name);
int find_position(Table *table, int key);
int insert(Table *table, int key, int info);
Table *find_one_release(Table *table, int key, int release);
Table *find_releases(Table *table, int key);
int delete_one_release(Table *table, int key, int release);
int delete_releases(Table *table, int key);
#endif
