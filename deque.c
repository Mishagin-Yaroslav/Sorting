#include <stdlib.h>
#include "deque.h"

int is_empty(Deque *d) {
    return d->BegL == NULL && d->EndL == NULL;
}

void push_front(Deque *d, int number) {
    Elem *p = malloc(sizeof(Elem));
    p->inf = number;
    p->left = NULL;
    p->right = d->BegL;

    if (is_empty(d)) {
        d->EndL = p;
    } else {
        d->BegL->left = p;
    }

    d->BegL = p;
}

void push_back(Deque *d, int number) {
    Elem *p = malloc(sizeof(Elem));
    p->inf = number;
    p->left = d->EndL;
    p->right = NULL;

    if (is_empty(d)) {
        d->BegL = p;
    } else {
        d->EndL->right = p;
    }

    d->EndL = p;
}

int pop_front(Deque *d) {
    Elem *p = d->BegL;
    int number = p->inf;
    d->BegL = p->right;

    if (d->BegL != NULL) {
        d->BegL->left = NULL;
    } else {
        d->EndL = NULL;
    }

    free(p);
    return number;
}

int pop_back(Deque *d) {
    Elem *p = d->EndL;
    int number = p->inf;
    d->EndL = p->left;

    if (d->EndL != NULL) {
        d->EndL->right = NULL;
    } else {
        d->BegL = NULL;
    }

    free(p);
    return number;
}
