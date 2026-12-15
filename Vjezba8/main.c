#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include "stablo.h"

int main(void)
{
    TreePosition root = NULL;
    int number;
    int choice;

    while (1) {
        printf("\n");
        printf("============ OPTIONS ============\n");
        printf("1 - Insert element\n");
        printf("2 - Print tree inorder\n");
        printf("3 - Print tree preorder\n");
        printf("4 - Print tree postorder\n");
        printf("5 - Print tree level order\n");
        printf("6 - Delete element from tree\n");
        printf("7 - Find element in tree\n");
        printf("8 - Exit\n");
        printf("=================================\n");
        printf("Your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input!\n");
            while (getchar() != '\n') {
                /* Ciscenje ulaza */
            }
            continue;
        }

        switch (choice) {
        case 1:
            printf("Type in the value of the new element: ");
            if (scanf("%d", &number) != 1) {
                printf("Invalid input!\n");
                while (getchar() != '\n') {
                    /* Ciscenje ulaza */
                }
                break;
            }

            root = insert(root, number);
            break;

        case 2:
            printf("Tree inorder:");
            if (root == NULL) {
                printf(" Tree is empty!");
            }
            else {
                print_inorder(root);
            }
            printf("\n");
            break;

        case 3:
            printf("Tree preorder:");
            if (root == NULL) {
                printf(" Tree is empty!");
            }
            else {
                print_preorder(root);
            }
            printf("\n");
            break;

        case 4:
            printf("Tree postorder:");
            if (root == NULL) {
                printf(" Tree is empty!");
            }
            else {
                print_postorder(root);
            }
            printf("\n");
            break;

        case 5:
            printf("Tree level order:");
            print_level_order(root);
            printf("\n");
            break;

        case 6:
            printf("Insert value of element you want to delete: ");
            if (scanf("%d", &number) != 1) {
                printf("Invalid input!\n");
                while (getchar() != '\n') {
                    /* Ciscenje ulaza */
                }
                break;
            }

            if (search_for_element(root, number) == NULL) {
                printf("There is no element with that value in this tree!\n");
            }
            else {
                root = delete_element(root, number);
                printf("Element deleted successfully!\n");
            }
            break;

        case 7:
            printf("Insert element you want to find: ");
            if (scanf("%d", &number) != 1) {
                printf("Invalid input!\n");
                while (getchar() != '\n') {
                    /* Ciscenje ulaza */
                }
                break;
            }

            if (search_for_element(root, number) != NULL) {
                printf("There is an element with that value in this tree!\n");
            }
            else {
                printf("There is no element with that value in this tree!\n");
            }
            break;

        case 8:
            free_tree(root);
            printf("Memory successfully freed!\n");
            return EXIT_SUCCESS;

        default:
            printf("Error, try again!\n");
            break;
        }
    }
}
