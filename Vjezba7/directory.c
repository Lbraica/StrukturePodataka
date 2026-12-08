#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "directory.h"

Dir_position make_new_dir(char* dir_name) {

    Dir_position new_dir = (Dir_position)malloc(sizeof(Dir));

    if (new_dir == NULL) {
        return NULL;
    }

    strcpy(new_dir->name, dir_name);
    new_dir->sibling = NULL;
    new_dir->child = NULL;

    return new_dir;
}


Dir_position insert_sorted(Dir_position current, Dir_position new_dir) {

    if (current == NULL || strcmp(current->name, new_dir->name) > 0) {
        new_dir->sibling = current;
        return new_dir;
    }

    current->sibling = insert_sorted(current->sibling, new_dir);

    return current;
}


Dir_position change_dir(Dir_position current, char* name) {

    if (current == NULL) {
        return NULL;
    }

    Dir_position temp = current->child;

    while (temp != NULL && strcmp(temp->name, name) != 0) {
        temp = temp->sibling;
    }

    return temp;
}


int print_dir(Dir_position current) {

    if (current == NULL) {
        return EXIT_FAILURE;
    }

    Dir_position temp = current->child;

    printf("\nDirectory: %s\n", current->name);

    if (temp == NULL) {
        printf("Directory is empty.\n");
        return EXIT_SUCCESS;
    }

    while (temp != NULL) {
        printf("%s\n", temp->name);
        temp = temp->sibling;
    }

    return EXIT_SUCCESS;
}


void free_dir(Dir_position current) {

    if (current == NULL) {
        return;
    }

    free_dir(current->child);
    free_dir(current->sibling);

    free(current);
}
