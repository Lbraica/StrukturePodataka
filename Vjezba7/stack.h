#ifndef STACK_H
#define STACK_H

#include "directory.h"

struct _stack;
typedef struct _stack* Stack_position;

typedef struct _stack {
    Dir_position directory;
    Stack_position next;
} Stack;

int push_on_stack(Dir_position current, Stack_position head);
Dir_position cd_back(Stack_position head);
void free_stack(Stack_position head);

#endif
