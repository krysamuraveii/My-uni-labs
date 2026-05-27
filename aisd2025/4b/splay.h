#ifndef SPLAY_H
#include <stdio.h>
#define SPLAY_H

typedef struct TreeNode{
	unsigned int key;
	unsigned int info;
	struct TreeNode *left;
	struct TreeNode *right;
	struct TreeNode *parent;
} TreeNode;

void free_tree(TreeNode *root);
int input_check(int *data);
int import_txt(TreeNode **root, char *name);
TreeNode *left_rotate(TreeNode *node);
TreeNode *right_rotate(TreeNode *node);
TreeNode *splay(TreeNode *node);
void find_all_smallest(TreeNode *root, unsigned int key, TreeNode ***vector, int *count);
TreeNode **find_smallest(TreeNode **root, unsigned int number, int *count);
TreeNode *create_node(unsigned int key, unsigned int info);
int tree_insert(TreeNode **root, unsigned int key, unsigned int info);
int tree_delete(TreeNode **root, unsigned int key, int number);
void tree_print(TreeNode *root, int level);
void vector_print(TreeNode **vector, int count);
TreeNode **tree_search(TreeNode **root, unsigned int key, int *count);
void tree_inorder(TreeNode *root, int number);
void export_dot(TreeNode *root, FILE *file);
void print_dot(TreeNode * root);
#endif
