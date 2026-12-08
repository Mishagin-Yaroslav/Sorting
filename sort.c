#include "deque.h"
#include "sort.h"

void bubble_sort(int count)
{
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
