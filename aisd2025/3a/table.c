#include <stdio.h>
#include <stdlib.h>
#include "table.h"

void free_struct(Table *table){
	if (!table){
		return;
	}
	for (int i = 0; i < table->count; i++){
		Node *current = table->table[i].node;
		while(current){
			Node *temp = current;
			current = current->next;
			free(temp);
		}
	}
	free(table->table);
	free(table);
}

int input_check(int *data){
	int res = scanf("%d", data);
	if (res == EOF){
		return 3;
	}
	if ((res != 1) && (*data <= 0)){
		scanf("%*[^\n]");
		scanf("%*c");
		return 1;
	}
	return 0;
}

void print(Table *table){
	if (!table){
		return;
	}
	printf("count: %d, size = %d\n", table->count, table->size);
	for (int i = 0; i< table->count; i++){
		if (table->table[i].node != NULL){
			printf("element %d: key = %d\n", i, table->table[i].key);
			Node *current = table->table[i].node;
			while(current){
				printf("  release: %d, info = %d\n", current->release, current->info);
				current = current->next;
			}
		}
	}	
}

int init_table(Table **table, int tsize){
	(*table) = calloc(1, sizeof(Table));
	if (!(*table)){
		return 1;
	}
	(*table)->size = tsize;
	(*table)->count = 0;
	(*table)->table = calloc(tsize, sizeof(KeySpace));
	if (!(*table)->table){
		free(*table);
		return 1;
	}
	return 0;
}

int input_txt(Table **table, char *name){
	FILE *file = fopen(name, "r");
	if (!file){
		return 1;
	}
	int tsize = 0;	
	if (fscanf(file, "%d", &tsize) != 1){
		fclose(file);
		return 1;
	}
	if (init_table(table, tsize) != 0){
		fclose(file);
		return 1;
	}
	int key = 0;
	int info = 0;
	for (int i = 0; i < tsize; i++){
		if (fscanf(file, "%d %d", &key, &info) != 2){
			free_struct((*table));
			fclose(file);
			return 1;
		}
		if(insert((*table), key, info) != 0){
			return 1;
		}
	}
	fclose(file);
	return 0;
	
}

int find_position(Table *table, int key){
	for(int i = 0; i < table->size; i++){
		if (table->table[i].node == NULL){
			return i;
		}
		if (table->table[i].key == key){
			return i;
		}
	}
	return -1;
}


int insert(Table *table, int key, int info){
	int pos = find_position(table, key);
	if (pos == -1){
		return -1;
	}
	Node *newnode = malloc(sizeof(Node));
	if (!newnode) return 1;
	newnode->info = info;
	newnode->next = NULL;
	if (table->table[pos].node != NULL && table->table[pos].key == key){
		Node *current = table->table[pos].node;
		while (current->next){
			current = current->next;
		}
		newnode->release = current->release + 1;
		current->next = newnode;
	}
	else{
		table->table[pos].key = key;
		newnode->release = 1;
		table->table[pos].node = newnode;
		table->count++;
	}
	return 0;
}

Table *find_one_release(Table *table, int key, int release){
	Table *result = NULL;
	if(init_table(&result, table->size) != 0){
		return NULL;
	}
	int pos = find_position(table, key);
	if (pos == -1 || table->table[pos].node == NULL || table->table[pos].key != key){
		return result;
	}
	Node *current = table->table[pos].node;
	while(current){
		if (current->release == release){
			insert(result, key, current->info);
			break;
		}
		current = current->next;	
	}
	return result;
}

Table *find_releases(Table *table, int key){
	Table *result = NULL;
	if(init_table(&result, table->size) != 0){
		return NULL;
	}
	int pos = find_position(table, key);
	if (pos == -1 || table->table[pos].node == NULL || table->table[pos].key != key){
		return result;
	}
	Node *current = table->table[pos].node;
	while(current){
		insert(result, key, current->info);
		current = current->next;	
	}
	return result;
}

int delete_one_release(Table *table, int key, int release){
	int pos = find_position(table, key);
	if (pos == -1 || table->table[pos].node == NULL || table->table[pos].key != key){
		return 1;
	}
	Node *current = table->table[pos].node;
	Node *prev = NULL;
	while(current){
		if (current->release == release){
			if (prev == NULL){
				table->table[pos].node = current->next;
			}
			else{
				prev->next = current->next;
			}
			free(current);
			Node *temp = table->table[pos].node;
			int new_index = 1;
			while(temp){
				temp->release = new_index++;
				temp = temp->next;
			}
			if (table->table[pos].node == NULL){
				int lastpos = -1;
				for(int i = 0; i<table->size; i++){
					if (i == pos) continue;
					if (table->table[i].node && table->table[pos].key != 0){
						lastpos = i;
					}
				}
				if (lastpos != -1){
					table->table[pos] = table->table[lastpos];
					table->table[lastpos].node = NULL;
					table->table[lastpos].key = 0;
				}
				else{
					table->table[pos].key = 0;
				}
				table->count--;	
			}
			
			return 0;
		}
		prev = current;
		current = current->next;
	}
	return 1;
}

int delete_releases(Table *table, int key){
	int pos = find_position(table, key);
	if (pos == -1 || table->table[pos].node == NULL || table->table[pos].key != key){
		return 1;
	}
	Node *current = table->table[pos].node;
	while(current){
		Node *temp = current;
		current = current->next;
		free(temp);
	}
	int lastpos = -1;
	for(int i = 0; i<table->size; i++){
		if (i == pos) continue;
		if (table->table[i].node && table->table[pos].key != 0){
			lastpos = i;
		}
	}
	if (lastpos != -1){
		table->table[pos] = table->table[lastpos];
		table->table[lastpos].node = NULL;
		table->table[lastpos].key = 0;
	}
	else{
		table->table[lastpos].node = NULL;
		table->table[pos].key = 0;
	}
	table->count--;
	return 0;
}
