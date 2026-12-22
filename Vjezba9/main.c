#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "tree.h"

#define ARRAY_SIZE 10

int main(void) {

    int i;
    int array[ARRAY_SIZE] = { 2, 5, 7, 8, 11, 1, 4, 2, 3, 7 };

    char filename[256];

    Tree_position root = NULL;
    Tree_position new_node = NULL;

    srand((unsigned int)time(NULL));

    printf("Insert filename: ");
    scanf("%255s", filename);

    // Generate random numbers
    for (i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 80 + 10;
    }

    // Insert elements into the tree
    for (i = 0; i < ARRAY_SIZE; i++) {

        new_node = make_new_node(array[i]);

        if (new_node == NULL) {
            printf("Memory not allocated correctly!\n");
            free_tree(root);
            return EXIT_FAILURE;
        }

        root = insert(root, new_node);
    }

    // Print original tree
    printf("\nTree before replace:\n");
    print_inorder(root);

    // Write original tree to file
    if (save_tree(filename, root, "w") == EXIT_SUCCESS) {
        printf("\nOriginal tree saved to file.");
    }

    // Replace elements
    replace(root);

    // Print replaced tree
    printf("\n\nTree after replace:\n");
    print_inorder(root);

    // Append replaced tree to file
    if (save_tree(filename, root, "a") == EXIT_SUCCESS) {
        printf("\nReplaced tree saved to file.");
    }

    // Free allocated memory
    free_tree(root);

    printf("\n\nMemory successfully freed.\n");

    return EXIT_SUCCESS;
}
