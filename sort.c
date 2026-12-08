#include "deque.h"
#include "sort.h"

void bubble_sort(int count)
{
    for (int pass = 0; pass < count - 1; pass++) {
        int current = pop_front();

        for (int i = 0; i < count - 1; i++) {
            int next = pop_front();

            if (current > next) {
                push_back(next);
            } else {
                push_back(current);
                current = next;
            }
        }

        push_back(current);
    }
}
