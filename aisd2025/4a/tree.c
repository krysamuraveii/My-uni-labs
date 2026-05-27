#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "tree.h"

void free_tree(TreeNode *root){
	if (!root) {
		return;
	}
	free_tree(root->left);
	free_tree(root->right);
	free(root->info);
	free(root);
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

int import_txt(TreeNode **root, char *name){
	FILE *file = fopen(name, "r");
	if (!file){
    	return 1;
	}
	int tsize = 0;
	if (fscanf(file, "%d", &tsize) != 1){
		fclose(file);
		return 1;
	}
	unsigned int key = 0;
	char info[256];
	for (int i = 0; i < tsize; i++){
		if (fscanf(file, "%u %s", &key, info) != 2){
		    free_tree(*root);
	   	    fclose(file);
	        return 1;
	    }
	    if(tree_insert(root, key, info) != 0){
	    	return 1;
	    }
	}
	fclose(file);
	return 0;
}

TreeNode *find_smallest(TreeNode *root){
	if (root == NULL) {
		return NULL;
	}
	TreeNode *current = root;
	while (current->left != NULL){
		current = current->left;
	}
	return current;
}

TreeNode *create_node(unsigned int key, char *info){
	TreeNode *node = malloc(sizeof(TreeNode));
	if (!node) {
		return NULL;
	}
	node->key = key;
	node->info = strdup(info);
	node->left = node->right = node->next = node->prev = NULL;
	return node;
}

int tree_insert(TreeNode **root, unsigned int key, char *info){
	if (!root){
		return 1;	
	} 
	if (*root == NULL){
		*root = create_node(key, info);
		if (!(*root)) return 1;
		return 0;
	}
	TreeNode *current = *root;
	TreeNode *parent = NULL;
	while(current != NULL){
		parent = current;
		if (key < current->key){
			current = current->left;
		}
		else{
			current = current->right;
		}
	}
	TreeNode *new = create_node(key, info);
	if (!new) {
		return 1;
	}
	if (key < parent->key){
		parent->left = new;
	}
	else{
		parent->right = new;
	}
	return 0;
}

int tree_delete(TreeNode **root, unsigned int key){
	if (!root || !(*root)){
		return 1;	
	} 
	TreeNode *current = *root;
	TreeNode *parent = NULL;
	while(current != NULL && current->key != key){
		parent = current;
		if (key < current->key){
			current = current->left;
		}
		else{
			current = current->right;
		}
	}
	if (current == NULL) {
		return 1;
	}
	if (current->left && current->right){
		TreeNode * curParent = current;
		TreeNode * cur = current->right;
		while(cur->left){
			curParent = cur;
			cur = cur->left;
		}
		current->key = cur->key;
		free(current->info);
		current->info = strdup(cur->info);
		parent = curParent;
		current = cur;
	}
	TreeNode *child = (current->left) ? current->left : current->right;
	if (parent == NULL){
		*root = child;
	} 
	else if(parent->left == current){
		parent->left = child;
	}
	else{
		parent->right = child;
	}
	free(current->info);
	free(current);
	return 0;
}

void tree_print(TreeNode *root, int level){
	if (!root){ 
		return;
	}
	tree_print(root->right, level + 1);
	for (int i = 0; i < level; i++){
		printf(" ");
	}
	printf("%u (%s)\n", root->key, root->info);
	tree_print(root->left, level + 1);
}

TreeNode *tree_search(TreeNode *root, unsigned int key, int number){
	TreeNode *current = root;
	while(current!= NULL){
		if (key < current->key){
			current = current->left;
		}
		else if(key>current->key){
			current = current->right;
		}
		else{
			number--;
			if (number == 0) return current;
			current = current->right;
		}
	}
	return NULL;
}

void update_inorder(TreeNode *node, TreeNode **prev){
	if (!node){
		return;	
	} 
	update_inorder(node->left, prev);
	node->prev = *prev;
	if (*prev) {
		(*prev)->next = node;
	}
	*prev = node;
	update_inorder(node->right, prev);
}


void tree_inorder(TreeNode *root){
	if(!root){
		return;
	}
	TreeNode *prev = NULL;
	update_inorder(root, &prev);
	TreeNode *current = find_smallest(root);
	printf("Inorder:\n");
	while (current){
		printf("%u (%s)\n", current->key, current->info);
		current = current->next;
	}
}

void export_dot(TreeNode *root, FILE *file){
	if (!root){ 
		return;
	}
	if (root->left !=  NULL){
		fprintf(file, "    %u -> %u;\n", root->key, root->left->key);
		export_dot(root->left, file);
	}
	if (root->right !=  NULL){
		fprintf(file, "    %u -> %u;\n", root->key, root->right->key);
		export_dot(root->right, file);
	}
}

void print_dot(TreeNode *root){
	FILE *file = fopen("tree.dot", "w");
	if (!file) return;
	fprintf(file, "digraph G {\n");
	export_dot(root, file);
	fprintf(file, "}\n");
	fclose(file);
}
