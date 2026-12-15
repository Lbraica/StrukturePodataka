#ifndef STABLO_H
#define STABLO_H

typedef struct _tree* TreePosition;

typedef struct _tree {
    int number;
    TreePosition left;
    TreePosition right;
} Tree;

/* Funkcije za rad s binarnim stablom pretrazivanja */
TreePosition make_new_tree_node(int number);
TreePosition insert(TreePosition root, int number);
TreePosition search_for_element(TreePosition root, int number);
TreePosition delete_element(TreePosition root, int number);

void print_inorder(TreePosition root);
void print_preorder(TreePosition root);
void print_postorder(TreePosition root);
int print_level_order(TreePosition root);

void free_tree(TreePosition root);

#endif
