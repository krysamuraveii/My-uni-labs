#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "hash.h"

unsigned int hash1(const char *str, int capacity){
	unsigned int hash = 0;
	for(int i = 0; str[i]; i++){
		hash += str[i];
	}
	return hash % capacity;
}

unsigned int hash2(const char *str, int capacity){
	unsigned int hash = 1;
	for(int i = 0; str[i]; i++){
		hash = hash*37 + str[i];
	}
	return ((hash + 1) % capacity);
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

void free_struct(Table *table){
	if (!table){
		return;
	}
	for (int i = 0; i<table->capacity; i++){
		if (table->data[i].busy == 1){
			free(table->data[i].key);
			free(table->data[i].info);
		}
	}
	free(table->data);
	free(table);
}

void print_table(Table *table){
	if (!table){
		return;
	}
	printf("Table count: %d, capacity: %d\n", table->count, table->capacity);
	for (int i = 0; i < table->capacity; i++){
		Keyspace *curr = &table->data[i];
		if (curr->busy == 1){
			printf("%d) key: %s, release: %d, info: %s\n", i, curr->key, curr->release, curr->info);
		}
	}
}

int init_table(Table **table, int tsize){
	(*table) = calloc(1, sizeof(Table));
	if (!(*table)){
		return 1;
	}
	(*table)->capacity = tsize;
	(*table)->count = 0;
	(*table)->data = calloc(tsize, sizeof(Keyspace));
	if (!(*table)->data){
		return 1;
	}
	for (int i = 0; i < tsize; i++){
		(*table)->data[i].busy = 0;
	}
	return 0;
}

int find_position(Table *table, char *key){
	unsigned int h1 = hash1(key, table->capacity);
	unsigned int h2 = hash2(key, table->capacity);
	for (int i = 0; i < table->capacity; i++){
		int idx = (h1 + i*h2) % table->capacity;
		Keyspace *curr = &table->data[idx];
		if (curr->busy == 0){
			return idx;
		}
	}
	return -1;
}

int find_key(Table *table, char *key){
	unsigned int h1 = hash1(key, table->capacity);
	unsigned int h2 = hash2(key, table->capacity);
	for (int i = 0; i < table->capacity; i++){
		int idx = (h1 + i*h2) % table->capacity;
		Keyspace *curr = &table->data[idx];
		if (curr->busy == 1 && strcmp(curr->key, key) == 0){
			return idx;
		}
	}
	return -1;
}

int insert(Table *table, char *key, char *info){
	if (table->count == table->capacity){
		return 1;
	}
	int idx = find_position(table, key);
	if (idx == -1){
		return 2;
	}
	int release = 1;
	for(int i = 0; i< table->capacity; i++){
		if (table->data[i].busy == 1 && strcmp(table->data[i].key, key) == 0){
			if (table->data[i].release >= release){
				release = table->data[i].release + 1;
			}
		}
	}
	table->data[idx].key= strdup(key);
	table->data[idx].info = strdup(info);
	table->data[idx].release = release;
	table->data[idx].busy = 1;
	table->count++;
	return 0;
}

Keyspace* search(Table *table, const char *key, int *found_count){
	if (!found_count){
		return NULL;
	}
	*found_count = 0;
	for(int i = 0; i<table->capacity; i++){
		if (table->data[i].busy == 1 && strcmp(table->data[i].key, key) == 0){
			(*found_count)++;
		}
	}
	if ((*found_count) == 0){
		return NULL;
	}
	Keyspace *res = malloc((*found_count) *sizeof(Keyspace));
	if (!res){
		*found_count = 0;
		return NULL;
	}
	int j = 0;
	for (int i = 0; i < table->capacity; i++){
		if (table->data[i].busy == 1 && strcmp(table->data[i].key, key) == 0){
			res[j] = table->data[i];
			res[j].key = strdup(table->data[i].key);
			res[j].info = strdup(table->data[i].info);
			j++;
		}
	}
	return res;
}

Keyspace *search_one_release(Table *table, const char *key, int release){
	for (int i = 0; i < table->capacity; i++){
		if (table->data[i].busy == 1 && strcmp(table->data[i].key, key) == 0 && table->data[i].release == release){
			Keyspace *result = malloc(sizeof(Keyspace));
			if (result){
				result->busy = table->data[i].busy;
				result->release = table->data[i].release;
				result->key = strdup(table->data[i].key);
				result->info = strdup(table->data[i].info);
			}
			return result;
		}
	}
	return NULL;
}

int delete_all_releases(Table *table, const char *key){
	int found = 0;
	for(int i = 0; i < table->capacity; i++){
		if (table->data[i].busy == 1 && strcmp(table->data[i].key, key) == 0){
			free(table->data[i].key);
			free(table->data[i].info);
			table->data[i].release = 0;
			table->data[i].busy = 0;
			table->count--;
			found = 1;
		}
	}
	return found ? 0 : 1;
}

void free_found(Keyspace *arr, int size){
	if(!arr){
		return;
	}
	for (int i = 0; i < size; i++){
		free(arr[i].key);
		free(arr[i].info);
	}
	free(arr);
}

void print_found(Keyspace *arr, int size){
	if (!arr){
		return;
	}
	for (int i = 0; i < size; i++){
		printf("%d) key: %s, release: %d, info: %s\n", i, arr[i].key, arr[i].release, arr[i].info);
	}
}

int import_bin(Table **table, char *name){
	FILE *file = fopen(name, "rb");
	if (!file){
		return 1;
	}
	int capacity = 0;
	fread(&capacity, sizeof(int), 1, file);
	if (init_table(table, capacity) != 0){
		fclose(file);
		return 1;
	}
	for (int i = 0; i < capacity; i++){
		int key_len = 0;
		if (fread(&key_len, sizeof(int), 1, file) != 1){
			break;
		}
		char *key = malloc(key_len);
		if (!key) break;
		fread(key, sizeof(char), key_len, file);
		int info_len = 0;
		if (fread(&info_len, sizeof(int), 1, file)!=1){
			free(key);
			break;
		}
		char *info = malloc(info_len);
		if (!info){
			free(key);
			break;
		}
		fread(info, sizeof(char), info_len, file);
		if (insert((*table), key, info) == 1){
			free(key);
			free(info);
			fclose(file);
			return 1;
		}
		free(key);
		free(info);
	}
	fclose(file);
	return 0;
}

int export_bin(Table *table, char *name){
	FILE *file = fopen(name, "wb");
	if (!file){
		return 1;
	}
	fwrite(&table->capacity, sizeof(int), 1, file);
	for (int i = 0; i < table->capacity; i++){
		Keyspace curr = table->data[i];
		if (curr.busy == 1){
			int key_len = strlen(curr.key) + 1;
			fwrite(&key_len, sizeof(int), 1, file);
			fwrite(curr.key, sizeof(char), key_len, file);
			int info_len = strlen(curr.info) + 1;
			fwrite(&info_len, sizeof(int), 1, file);
			fwrite(curr.info, sizeof(char), info_len, file);
		}
	}
	fclose(file);
	return 0;
}
