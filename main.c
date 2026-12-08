#include <stdio.h>
#include <string.h>
#include <time.h>

#include "deque.h"
#include "sort.h"

int main(int argc, char *argv[]) {
    FILE *fp;
    int count, number;
    int ch;

    clock_t start, end;
    double bubble_time, tree_time;
    long long t;

    if (argc != 1) {
        if (argc != 3 || strcmp(argv[1], "--file") != 0) {
            printf("Использование: %s --file имя_файла\n", argv[0]);
            return 1;
        }

        fp = fopen(argv[2], "r");

        if (fp == NULL) {
            printf("Не удалось открыть файл\n");
            return 1;
        }

        while ((ch = getc(fp)) != EOF) {
            putchar(ch);
        }

        if (ferror(fp)) {
            printf("Ошибка чтения файла\n");
            fclose(fp);
            return 1;
        }

        fclose(fp);

        return 0;
    }


    printf("Введите количество чисел:\n");

    if (scanf("%d", &count) != 1 || count <= 0) {
        printf("Некорректное количество чисел\n");
        return 1;
    }

    printf("Введите числа через пробел:\n");

    for (int i = 0; i < count; i++) {
        if (scanf("%d", &number) != 1) {
            printf("Ошибка ввода\n");

            while (!is_empty()) {
                pop_front();
            }

            return 1;
        }

        push_back(number);
    }


    fp = fopen("result.txt", "w");

    if (fp == NULL) {
        printf("Не удалось открыть файл\n");

        while (!is_empty()) {
            pop_front();
        }

        return 1;
    }

    fprintf(fp, "Исходный ряд:\n");

    for (int i = 0; i < count; i++) {
        number = pop_front();
        fprintf(fp, "%d ", number);
        push_back(number);
    }

    fprintf(fp, "\n");



    start = clock();

    bubble_sort(count);

    end = clock();

    bubble_time = (double)(end - start) / CLOCKS_PER_SEC;

    printf("Пузырьковая сортировка:\n");
    fprintf(fp, "Пузырьковая сортировка:\n");

    while (!is_empty()) {
        number = pop_front();

        printf("%d ", number);
        fprintf(fp, "%d ", number);
    }

    printf("\n");
    fprintf(fp, "\n");

    if (ferror(fp)) {
        printf("Ошибка записи файла\n");
        fclose(fp);
        return 1;
    }

    if (fclose(fp) != 0) {
        printf("Ошибка закрытия файла\n");
        return 1;
    }


    fp = fopen("result.txt", "r");

    if (fp == NULL) {
        printf("Не удалось открыть файл\n");
        return 1;
    }

    while ((ch = getc(fp)) != '\n' && ch != EOF) {
    }

    for (int i = 0; i < count; i++) {
        if (fscanf(fp, "%d", &number) != 1) {
            printf("Ошибка чтения числа\n");

            while (!is_empty()) {
                pop_front();
            }

            fclose(fp);
            return 1;
        }

        push_back(number);
    }

    fclose(fp);


    fp = fopen("result.txt", "a");

    if (fp == NULL) {
        printf("Не удалось открыть файл\n");

        while (!is_empty()) {
            pop_front();
        }

        return 1;
    }

    start = clock();

    TreeSort(count);

    end = clock();

    tree_time = (double)(end - start) / CLOCKS_PER_SEC;

    printf("Пирамидальная сортировка:\n");
    fprintf(fp, "Пирамидальная сортировка:\n");

    while (!is_empty()) {
        number = pop_front();

        printf("%d ", number);
        fprintf(fp, "%d ", number);
    }

    printf("\n");
    fprintf(fp, "\n");



    printf("\nВремя выполнения сортировок:\n");
    fprintf(fp, "\nВремя выполнения сортировок:\n");

    t = (long long)(bubble_time * 1000000 + 0.5);

    if (t == 0) {
        printf("Улучшенная пузырьковая: время слишком мало для измерения\n");
        fprintf(fp, "Улучшенная пузырьковая: время слишком мало для измерения\n");
    } else {
        printf("Улучшенная пузырьковая: %lld,%06lld с\n",
               t / 1000000, t % 1000000);

        fprintf(fp, "Улучшенная пузырьковая: %lld,%06lld с\n",
                t / 1000000, t % 1000000);
    }


    t = (long long)(tree_time * 1000000 + 0.5);

    if (t == 0) {
        printf("Пирамидальная: время слишком мало для измерения\n");
        fprintf(fp, "Пирамидальная: время слишком мало для измерения\n");
    } else {
        printf("Пирамидальная: %lld,%06lld с\n",
               t / 1000000, t % 1000000);

        fprintf(fp, "Пирамидальная: %lld,%06lld с\n",
                t / 1000000, t % 1000000);
    }


    if (ferror(fp)) {
        printf("Ошибка записи файла\n");
        fclose(fp);
        return 1;
    }

    if (fclose(fp) != 0) {
        printf("Ошибка закрытия файла\n");
        return 1;
    }

    printf("Результаты сохранены в result.txt\n");

    return 0;
}