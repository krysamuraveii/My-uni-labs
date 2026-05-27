#ifndef TREE_H
#define TREE_H
#include <stdio.h>

typedef struct TreeNode{
	unsigned int key;
	char *info;
	struct TreeNode *left;
	struct TreeNode *right;
	struct TreeNode *next;
	struct TreeNode *prev;
}TreeNode;

void free_tree(TreeNode *root);
TreeNode *create_node(unsigned int key, char *info);
int tree_insert(TreeNode **root, unsigned int key, char *info);
int tree_delete(TreeNode **root, unsigned int key);
void tree_print(TreeNode *root, int level);
TreeNode *tree_search(TreeNode *root, unsigned int key, int number);
int input_check(int *data);
TreeNode *find_smallest(TreeNode *root);
int import_txt(TreeNode **root, char *name);
void update_inorder(TreeNode *node, TreeNode **prev);
void tree_inorder(TreeNode *root);
void export_dot(TreeNode *root, FILE *file);
void print_dot(TreeNode *root);
#endif
