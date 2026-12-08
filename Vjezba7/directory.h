#ifndef DIRECTORY_H
#define DIRECTORY_H

#define MAX_FILE_NAME 256

struct _dir;
typedef struct _dir* Dir_position;

typedef struct _dir {
    char name[MAX_FILE_NAME];
    Dir_position sibling;
    Dir_position child;
} Dir;

Dir_position make_new_dir(char* dir_name);
Dir_position insert_sorted(Dir_position current, Dir_position new_dir);
Dir_position change_dir(Dir_position current, char* name);
int print_dir(Dir_position current);
void free_dir(Dir_position current);

#endif
