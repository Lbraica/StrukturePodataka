#include <stdio.h>
#include <stdlib.h>
#include "stablo.h"

/* Pomocna struktura reda za level order obilazak */
typedef struct _queue {
    TreePosition node;
    struct _queue* next;
} QueueNode;

typedef struct {
    QueueNode* front;
    QueueNode* rear;
} Queue;

/* Stvara novi cvor stabla */
TreePosition make_new_tree_node(int number)
{
    TreePosition new_node = (TreePosition)malloc(sizeof(Tree));

    if (new_node == NULL) {
        printf("Memory not allocated correctly!\n");
        return NULL;
    }

    new_node->number = number;
    new_node->left = NULL;
    new_node->right = NULL;

    return new_node;
}

/* Umetanje elementa u binarno stablo pretrazivanja */
TreePosition insert(TreePosition root, int number)
{
    if (root == NULL) {
        return make_new_tree_node(number);
    }

    if (number < root->number) {
        root->left = insert(root->left, number);
    }
    else if (number > root->number) {
        root->right = insert(root->right, number);
    }
    else {
        printf("Element already exists in the tree!\n");
    }

    return root;
}

/* Inorder: lijevo podstablo, korijen, desno podstablo */
void print_inorder(TreePosition root)
{
    if (root == NULL) {
        return;
    }

    print_inorder(root->left);
    printf(" %d", root->number);
    print_inorder(root->right);
}

/* Preorder: korijen, lijevo podstablo, desno podstablo */
void print_preorder(TreePosition root)
{
    if (root == NULL) {
        return;
    }

    printf(" %d", root->number);
    print_preorder(root->left);
    print_preorder(root->right);
}

/* Postorder: lijevo podstablo, desno podstablo, korijen */
void print_postorder(TreePosition root)
{
    if (root == NULL) {
        return;
    }

    print_postorder(root->left);
    print_postorder(root->right);
    printf(" %d", root->number);
}

/* Dodavanje cvora na kraj reda */
static int enqueue(Queue* queue, TreePosition node)
{
    QueueNode* new_node = (QueueNode*)malloc(sizeof(QueueNode));

    if (new_node == NULL) {
        printf("\nMemory not allocated correctly!\n");
        return -1;
    }

    new_node->node = node;
    new_node->next = NULL;

    if (queue->rear == NULL) {
        queue->front = new_node;
    }
    else {
        queue->rear->next = new_node;
    }

    queue->rear = new_node;
    return 0;
}

/* Uklanjanje cvora s pocetka reda */
static TreePosition dequeue(Queue* queue)
{
    QueueNode* temp;
    TreePosition node;

    if (queue->front == NULL) {
        return NULL;
    }

    temp = queue->front;
    node = temp->node;
    queue->front = temp->next;

    if (queue->front == NULL) {
        queue->rear = NULL;
    }

    free(temp);
    return node;
}

/* Level order: obilazak stabla po razinama, koristeci red */
int print_level_order(TreePosition root)
{
    Queue queue = { NULL, NULL };
    TreePosition current;

    if (root == NULL) {
        printf("Tree is empty!\n");
        return -1;
    }

    if (enqueue(&queue, root) != 0) {
        return -1;
    }

    while (queue.front != NULL) {
        current = dequeue(&queue);
        printf(" %d", current->number);

        if (current->left != NULL) {
            if (enqueue(&queue, current->left) != 0) {
                while (queue.front != NULL) {
                    dequeue(&queue);
                }
                return -1;
            }
        }

        if (current->right != NULL) {
            if (enqueue(&queue, current->right) != 0) {
                while (queue.front != NULL) {
                    dequeue(&queue);
                }
                return -1;
            }
        }
    }

    return 0;
}

/* Pronalaženje elementa u stablu */
TreePosition search_for_element(TreePosition root, int number)
{
    if (root == NULL || root->number == number) {
        return root;
    }

    if (number < root->number) {
        return search_for_element(root->left, number);
    }

    return search_for_element(root->right, number);
}

/* Pronalazenje najmanjeg elementa u podstablu */
static TreePosition find_min(TreePosition root)
{
    while (root != NULL && root->left != NULL) {
        root = root->left;
    }

    return root;
}

/* Brisanje elementa iz stabla */
TreePosition delete_element(TreePosition root, int number)
{
    TreePosition temp;

    if (root == NULL) {
        return NULL;
    }

    if (number < root->number) {
        root->left = delete_element(root->left, number);
    }
    else if (number > root->number) {
        root->right = delete_element(root->right, number);
    }
    else {
        /* Cvor nema lijevo dijete */
        if (root->left == NULL) {
            temp = root->right;
            free(root);
            return temp;
        }

        /* Cvor nema desno dijete */
        if (root->right == NULL) {
            temp = root->left;
            free(root);
            return temp;
        }

        /* Cvor ima oba djeteta: zamjena najmanjim iz desnog podstabla */
        temp = find_min(root->right);
        root->number = temp->number;
        root->right = delete_element(root->right, temp->number);
    }

    return root;
}

/* Oslobadanje memorije cijelog stabla */
void free_tree(TreePosition root)
{
    if (root == NULL) {
        return;
    }

    free_tree(root->left);
    free_tree(root->right);
    free(root);
}
