#include <stddef.h>

#include "deque.h"
#include "sort.h"

void bubble_sort(Deque *d) {
    int a, b;

    if (is_empty(d)) {
        return;
    }

    push_back(d, MARK);
    push_back(d, STOP);

    while (1) {
        a = pop_front(d);
        if (a == MARK) {
            break;
        }
        push_front(d, a);

        while (1) {
            a = pop_front(d);
            b = pop_front(d);
            if (b == MARK) {
                break;
            }
            if (a > b) {
                push_back(d, b);
                push_front(d, a);
            } else {
                push_back(d, a);
                push_front(d, b);
            }
        }

        push_back(d, MARK);
        push_back(d, a);

        while ((b = pop_front(d)) != STOP) {
            push_back(d, b);
        }
        push_back(d, STOP);
    }

    pop_back(d);
}

void tree_rebuild(Deque *d, int i, int v, int parent) {
    int left, right;

    if (i > parent) {
        push_front(d, v);
        return;
    }

    for (int k = 0; k < i; k++) {
        push_back(d, pop_front(d));
    }

    left = pop_front(d);
    right = pop_front(d);

    if (right != MARK && right > left && right > v) {
        push_back(d, left);

        tree_rebuild(d, 2 * i + 2, v, parent);

        push_front(d, pop_back(d));
        v = right;

    } else if (left > v) {
        push_front(d, right);

        tree_rebuild(d, 2 * i + 1, v, parent);

        v = left;

    } else {
        push_front(d, right);
        push_front(d, left);
    }

    for (int k = 0; k < i; k++) {
        push_front(d, pop_back(d));
    }

    push_front(d, v);
}

int has_child(Deque *d, int i) {
    int j = 2 * i + 1;
    int k = 0;
    int number;

    while (k < j) {
        number = pop_front(d);
        if (number == MARK) {
            push_front(d, number);
            break;
        }
        push_back(d, number);
        k++;
    }

    number = pop_front(d);
    push_front(d, number);

    while (k > 0) {
        push_front(d, pop_back(d));
        k--;
    }

    return number != MARK;
}

int last_parent(Deque *d, int *pair) {
    int parent = -1;
    int number;
    *pair = 0;

    push_back(d, pop_front(d));

    while ((number = pop_front(d)) != MARK) {
        push_back(d, number);
        parent++;

        number = pop_front(d);

        if (number == MARK) {
            *pair = 1;
            break;
        }

        push_back(d, number);
    }

    push_back(d, MARK);

    return parent;
}

void tree_sort(Deque *d) {
    int pair;
    int parent;
    int v;

    if (is_empty(d)) {
        return;
    }

    Deque sorted = {NULL, NULL};

    push_back(d, MARK);

    parent = last_parent(d, &pair);

    for (int i = 0; i < parent; i++) {
        push_back(d, pop_front(d));
    }

    for (int i = parent; i >= 0; i--) {
        v = pop_front(d);

        tree_rebuild(d, i, v, parent);

        if (i > 0) {
            push_front(d, pop_back(d));
        }
    }

    pop_back(d);

    while (!is_empty(d)) {
        push_front(&sorted, pop_front(d));

        if (is_empty(d)) {
            break;
        }

        v = pop_back(d);

        pair = !pair;

        if (!pair) {
            parent--;
        }

        push_back(d, MARK);
        tree_rebuild(d, 0, v, parent);
        pop_back(d);
    }

    while (!is_empty(&sorted)) {
        push_back(d, pop_front(&sorted));
    }
}