#include "deque.h"
#include "sort.h"

void bubble_sort(int count) {
    if (is_empty() || count <= 1) {
        return;
    }

    int left = 0;
    int right = count - 1;

    while (left < right) {
        int swapped = 0;


        for (int i = 0; i < left; i++) {
            push_back(pop_front());
        }

        int current = pop_front();
        for (int i = left; i < right; i++) {
            int next = pop_front();
            if (current > next) {
                push_back(next);
                swapped = 1;
            } else {
                push_back(current);
                current = next;
            }
        }
        push_back(current);


        for (int i = 0; i < count - 1 - right; i++) {
            push_back(pop_front());
        }

        if (!swapped) {
            break;
        }
        right--;
        if (left >= right) {
            break;
        }

        swapped = 0;


        for (int i = 0; i < count - 1 - right; i++) {
            push_front(pop_back());
        }

        current = pop_back();
        for (int i = right; i > left; i--) {
            int next = pop_back();
            if (next > current) {
                push_front(next);
                swapped = 1;
            } else {
                push_front(current);
                current = next;
            }
        }
        push_front(current);


        for (int i = 0; i < left; i++) {
            push_front(pop_back());
        }

        if (!swapped) {
            break;
        }
        left++;
    }
}

void TreeRebuild(int r, int q) {
    int i = r;
    int pp = 0;

    while (i < (q + 1) / 2 && !pp) {
        int j = 2 * i + 1;

        for (int k = 0; k < i; k++) {
            push_back(pop_front());
        }

        int v = pop_front();

        for (int k = i + 1; k < j; k++) {
            push_back(pop_front());
        }

        int left = pop_front();
        int right = 0;

        if (j < q) {
            right = pop_front();
        }

        int child = left;
        int next = j;

        if (j < q && right > left) {
            child = right;
            next = j + 1;
        }

        if (v >= child) {
            pp = 1;
        } else {
            if (next == j) {
                left = v;
            } else {
                right = v;
            }

            v = child;
        }

        if (j < q) {
            push_front(right);
        }

        push_front(left);

        for (int k = i + 1; k < j; k++) {
            push_front(pop_back());
        }

        push_front(v);

        for (int k = 0; k < i; k++) {
            push_front(pop_back());
        }

        i = next;
    }
}

void TreeSort(int count) {
    if (is_empty() || count <= 1) {
        return;
    }

    int k = count / 2;

    for (int i = k - 1; i >= 0; i--) {
        TreeRebuild(i, count - 1);
    }

    for (int i = count - 1; i >= 1; i--) {
        int maximum = pop_front();

        for (int j = 0; j < count - 1 - i; j++) {
            push_front(pop_back());
        }

        int last = pop_back();

        push_back(maximum);

        for (int j = 0; j < count - 1 - i; j++) {
            push_back(pop_front());
        }

        push_front(last);

        TreeRebuild(0, i - 1);
    }
}