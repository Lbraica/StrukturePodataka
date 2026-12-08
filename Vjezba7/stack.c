#include <stdio.h>
#include <stdlib.h>

#include "stack.h"

int push_on_stack(Dir_position current, Stack_position head) {

    Stack_position new = (Stack_position)malloc(sizeof(Stack));

    if (new == NULL) {
        printf("Memory allocation error!\n");
        return EXIT_FAILURE;
    }

    new->directory = current;
    new->next = head->next;
    head->next = new;

    return EXIT_SUCCESS;
}


Dir_position cd_back(Stack_position head) {

    if (head->next == NULL) {
        printf("You are already in the root directory!\n");
        return NULL;
    }

    Stack_position temp = head->next;
    Dir_position parent = temp->directory;

    head->next = temp->next;
    free(temp);

    return parent;
}


void free_stack(Stack_position head) {

    Stack_position temp;

    while (head->next != NULL) {
        temp = head->next;
        head->next = temp->next;
        free(temp);
    }
}
