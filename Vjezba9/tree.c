#include "tree.h"
#include <stdlib.h>

Tree_position make_new_node(int number) {

    Tree_position new_node = NULL;

    new_node = (Tree_position)malloc(sizeof(Tree));

    if (new_node == NULL) {
        return NULL;
    }

    new_node->number = number;
    new_node->left = NULL;
    new_node->right = NULL;

    return new_node;
}


Tree_position insert(Tree_position current, Tree_position new_node) {

    if (current == NULL) {
        return new_node;
    }

    if (new_node->number < current->number) {
        current->left = insert(current->left, new_node);
    }
    else {
        current->right = insert(current->right, new_node);
    }

    return current;
}


int replace(Tree_position current) {

    int value;

    if (current == NULL) {
        return 0;
    }

    value = current->number;

    current->number = replace(current->left) +
                      replace(current->right);

    return value + current->number;
}


int print_inorder(Tree_position current) {

    if (current == NULL) {
        return EXIT_SUCCESS;
    }

    print_inorder(current->left);

    printf(" %d", current->number);

    print_inorder(current->right);

    return EXIT_SUCCESS;
}


int write_inorder(FILE* output, Tree_position current) {

    if (current == NULL) {
        return EXIT_SUCCESS;
    }

    write_inorder(output, current->left);

    fprintf(output, "%d ", current->number);

    write_inorder(output, current->right);

    return EXIT_SUCCESS;
}


int save_tree(char* filename, Tree_position root, char* mode) {

    FILE* output = NULL;

    output = fopen(filename, mode);

    if (output == NULL) {
        printf("File %s didn't open!\n", filename);
        return FILE_DIDNT_OPEN_ERROR;
    }

    write_inorder(output, root);

    fprintf(output, "\n");

    fclose(output);

    return EXIT_SUCCESS;
}


void free_tree(Tree_position current) {

    if (current == NULL) {
        return;
    }

    free_tree(current->left);
    free_tree(current->right);

    free(current);
}
