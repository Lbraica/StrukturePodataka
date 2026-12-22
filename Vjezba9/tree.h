#ifndef TREE_H
#define TREE_H

#include <stdio.h>

#define MEMORY_NOT_ALLOCATED_CORRECT (-1)
#define FILE_DIDNT_OPEN_ERROR (-1)

typedef struct _tree* Tree_position;

typedef struct _tree {
    int number;
    Tree_position left;
    Tree_position right;
} Tree;

Tree_position make_new_node(int number);
Tree_position insert(Tree_position current, Tree_position new_node);

int replace(Tree_position current);
int print_inorder(Tree_position current);
int write_inorder(FILE* output, Tree_position current);

int save_tree(char* filename, Tree_position root, char* mode);

void free_tree(Tree_position current);

#endif
