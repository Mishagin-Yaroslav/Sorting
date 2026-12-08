#include <stdio.h>
#include <stdlib.h>

#include "deque.h"

Elem *BegL = NULL;
Elem *EndL = NULL;

int is_empty(void) {
    return BegL == NULL;
}

void push_front(int number) {
    Elem *p = malloc(sizeof(Elem));

    p->inf = number;
    p->left = NULL;
    p->right = BegL;

    if (BegL == NULL) {
        EndL = p;
    } else {
        BegL->left = p;
    }
    BegL = p;
}

void push_back(int number) {
    Elem *p = (Elem*)malloc(sizeof(Elem));

    p->inf = number;
    p->left = EndL;
    p->right = NULL;
    if (EndL == NULL) {
        BegL = p;
    } else {
        EndL->right = p;
    }
    EndL = p;
}

int pop_front(void) {
    if (BegL == NULL) {
        fprintf(stderr, "Ошибка: дек пуст\n");
        exit(EXIT_FAILURE);
    }

    Elem *p = BegL;
    int number = p->inf;

    BegL = p->right;

    if (BegL != NULL) {
        BegL->left = NULL;
    } else {
        EndL = NULL;
    }

    free(p);
    return number;
}

int pop_back(void)
{
    Elem *p = EndL;
    int number = p->inf;

    EndL = p->left;

    if (EndL != NULL) {
        EndL->right = NULL;
    } else {
        BegL = NULL;
    }

    free(p);
    return number;
}