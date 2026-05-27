#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "splay.h"
void vector_print(TreeNode **vector, int count){
	if (!vector){
		return;
	}
	for (int i = 0; i < count; i ++){
		printf("%u (%u)\n", vector[i]->key, vector[i]->info);		
	}
}


void free_tree(TreeNode *root){
	if (!root) {
		return;
	}
	free_tree(root->left);
	free_tree(root->right);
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
	unsigned int info = 0;
	for (int i = 0; i < tsize; i++){
		if (fscanf(file, "%u %u", &key, &info) != 2){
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
TreeNode *left_rotate(TreeNode *node){
	if (!node || !node->right){
		return node;
	}
	TreeNode *right = node->right;
	TreeNode *parent = node->parent;
	node->right = right->left;
	if (right->left != NULL){
		right->left->parent = node;
	}
	right->parent = parent;
	if (parent != NULL){
		if (parent->left == node){
			parent->left = right;
		}
		else{
			parent->right = right;
		}
	}
	right->left = node;
	node->parent = right;
	return right;
}

TreeNode *right_rotate(TreeNode *node){
	if (!node || !node->left){
		return node;
	}
	TreeNode *left = node->left;
	TreeNode *parent = node->parent;
	node->left = left->right;
	if (left->right != NULL){
		left->right->parent = node;
	}
	left->parent = parent;
	if(parent!= NULL){
		if (parent->left == node){
			parent->left = left;
		}
		else{
			parent->right = left;
		}
	}
	left->right = node;
	node->parent = left;
	return left;	
}

TreeNode *splay(TreeNode *node){
	if(!node){
		return NULL;
	}
	while (node->parent){
		TreeNode *parent = node->parent;
		TreeNode *grandparent = parent->parent;
		if (!grandparent){
			if (parent->left == node){
				node = right_rotate(parent);
			}
			else{
				node = left_rotate(parent);
			}
		}
		else if (grandparent->left == parent && parent->left == node){
			right_rotate(grandparent);
			node = right_rotate(parent);
		}
		else if(grandparent->right == parent && parent->right == node){
			left_rotate(grandparent);
			node = left_rotate(parent);
		}
		else if(grandparent->left == parent && parent->right == node){
			left_rotate(parent);
			node = right_rotate(grandparent);
		}
		else{
			right_rotate(parent);
			node = left_rotate(grandparent);
		}
	}
	return node;
}

void find_all_smallest(TreeNode *root, unsigned int key, TreeNode ***vector, int *count){
	if (!root){
		return;
	}
	find_all_smallest(root->left, key, vector, count);
	if (root->key == key){
		(*count)++;
		TreeNode **temp = realloc((*vector), (*count)*sizeof(TreeNode*));
		if (!temp){
			return;
		}
		*vector = temp;
		(*vector)[(*count)-1] = root;
	}
	find_all_smallest(root->right, key, vector, count);
}
TreeNode **find_smallest(TreeNode **root, unsigned int number, int *count){
	*count = 0;
	if (root == NULL) {
		return NULL;
	}
	TreeNode **vector = NULL;
	TreeNode *current = *root;
	TreeNode *min = NULL;
	while (current){
		if (current->key > number){
			min = current;
			current = current->left;	
		}
		else{
			current = current->right;
		}
	}
	if (min){
		find_all_smallest(*root, min->key, &vector, count);	
		if (*count > 0){
			*root = splay(vector[0]);
		}
	}
	return vector;
}

TreeNode *create_node(unsigned int key, unsigned int info){
	TreeNode *node = malloc(sizeof(TreeNode));
	if (!node) {
		return NULL;
	}
	node->key = key;
	node->info = info;
	node->left = node->right = node->parent = NULL;
	return node;
}

int tree_insert(TreeNode **root, unsigned int key, unsigned int info){
	if (!root){
		return 1;	
	} 
	if (*root == NULL){
		*root = create_node(key, info);
		if (!(*root)){
			return 1;	
		} 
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
	new->parent = parent;
	if (key < parent->key){
		parent->left = new;
	}
	else{
		parent->right = new;
	}
	*root = splay(new);
	return 0;
}

int tree_delete(TreeNode **root, unsigned int key, int number){
	if (!root || !(*root)){
		return 1;	
	} 
	TreeNode *current = *root;
	TreeNode *prev = NULL;
	while(current != NULL){
		prev = current;
		if (key < current->key){
			current = current->left;
		}
		else if(key > current->key){
			current = current->right;
		}
		else{
			number--;
			if (number == 0){
				break;
			}
			current = current->right;
		}
	}
	if (current == NULL) {
		if (prev){
			*root = splay(prev);
		}
		return 1;
	}
	if (current->left && current->right){
		TreeNode *cur = current->right;
		while(cur->left){
			cur = cur->left;
		}
		current->key = cur->key;
		current->info = cur->info;
		current = cur;
	}
	TreeNode *child = (current->left) ? current->left : current->right;
	TreeNode *parent = current->parent;
	if (child){
		child->parent = parent;
	}
	if (parent == NULL){
		*root = child;
	} 
	else if(parent->left == current){
		parent->left = child;
	}
	else{
		parent->right = child;
	}
	free(current);
	if (parent){
		*root = splay(parent);
	}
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
	printf("%u (%u)\n", root->key, root->info);
	tree_print(root->left, level + 1);
}

TreeNode **tree_search(TreeNode **root, unsigned int key, int *count){
	*count = 0;
	TreeNode **vector = NULL;
	if (!root || !(*root)){
		return NULL;
	}
	find_all_smallest(*root, key, &vector, count);
	if (*count>0){
		*root = splay(vector[0]);
	}
	return vector;
}

int count(unsigned int key){
	int count = 0;
	if (key == 0){
		return 1;
	}
	while( key>0){
		count++;
		key/=10;
	}
	return count;
}

void tree_inorder(TreeNode *root, int number){
	if(!root){
		return;
	}
	tree_inorder(root->left, number);
	if (count(root->key) == number){
		printf("%u (%u)\n", root->key, root->info);	
	}
	tree_inorder(root->right, number);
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
