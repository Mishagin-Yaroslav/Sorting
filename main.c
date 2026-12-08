#include <stdio.h>
#include <stdlib.h>

#include "main.h"
#include "deque.h"
#include "sort.h"


int main() {
    int count, number;

    printf("Введите количество цифр:\n");
    if (scanf("%d", &count) != 1 || count <= 0) {
        printf("Некорректное количество чисел\n");

        return 1;
    }

    printf("Введите числа через пробел:\n");
    for (int i = 0; i < count; i++) {
        if (scanf("%d", &number) != 1) {
            printf("Ошибка ввод\n");

            return 1;
        }
        
        push_back(number);
    }

    bubble_sort(count);

    printf("Отсортированный ряд:\n");
    while (!is_empty()) {
        printf("%d ", pop_front());
    }
    printf("\n");



    

}