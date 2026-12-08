#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "directory.h"
#include "stack.h"

int main(void) {

    int choice = 0;
    char name[MAX_FILE_NAME];

    Dir_position root = make_new_dir("C");

    if (root == NULL) {
        printf("Memory allocation error!\n");
        return EXIT_FAILURE;
    }

    Dir_position current = root;

    Stack top = { NULL, NULL };
    Stack_position head = &top;


    while (1) {

        printf("\n============ OPTIONS ============\n");
        printf("1 - md\n");
        printf("2 - cd dir\n");
        printf("3 - cd..\n");
        printf("4 - dir\n");
        printf("5 - exit\n");
        printf("=================================\n");

        printf("Your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input!\n");

            while (getchar() != '\n');

            continue;
        }

        switch (choice) {

        case 1:
        {
            printf("Enter name of new directory: ");
            scanf("%255s", name);

            if (change_dir(current, name) != NULL) {
                printf("Directory already exists!\n");
                break;
            }

            Dir_position new_dir = make_new_dir(name);

            if (new_dir == NULL) {
                printf("Memory allocation error!\n");
                break;
            }

            current->child = insert_sorted(current->child, new_dir);

            printf("Directory created successfully!\n");
            break;
        }

        case 2:
        {
            printf("Enter directory name: ");
            scanf("%255s", name);

            Dir_position temp = change_dir(current, name);

            if (temp == NULL) {
                printf("Directory not found!\n");
                break;
            }

            if (push_on_stack(current, head) == EXIT_SUCCESS) {
                current = temp;
                printf("You are now in directory: %s\n", current->name);
            }

            break;
        }

        case 3:
        {
            Dir_position temp = cd_back(head);

            if (temp != NULL) {
                current = temp;
                printf("You are now in directory: %s\n", current->name);
            }

            break;
        }

        case 4:
            print_dir(current);
            break;

        case 5:
            free_stack(head);
            free_dir(root);

            printf("Memory successfully freed!\n");

            return EXIT_SUCCESS;

        default:
            printf("Error! Try again.\n");
            break;
        }
    }

    return EXIT_SUCCESS;
}
