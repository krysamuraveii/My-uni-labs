#ifndef HASH_H
#define HASH_H

typedef struct Keyspace{
	int busy;
	char *key;
	char *info;
	int release;
}Keyspace;

typedef struct Table{
	Keyspace *data;
	int capacity;
	int count;
}Table;

unsigned int hash1(const char *str, int capacity);
unsigned int hash2(const char *str, int capacity);
int input_check(int *data);
void free_struct(Table *table);
void print_table(Table *table);
int init_table(Table **table, int tsize);
int find_position(Table *table, char *key);
int insert(Table *table, char *key, char *info);
Keyspace* search_one_release(Table *table, const char* key, int release);
int delete_all_releases(Table *table, const char *key);
void free_found(Keyspace *arr, int size);
void print_found(Keyspace *arr, int size);
Keyspace* search(Table *table, const char*key, int *found_count);
int import_bin(Table **table, char *name);
int export_bin(Table *table, char *name);
#endif
