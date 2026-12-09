#include <stdio.h>
#include <string.h>
#include <time.h>

#include "deque.h"
#include "sort.h"

int main(int argc, char *argv[]) {
    char rest[256];
    while (1) {
        do {
            FILE *fp;
            int failed = 0;
            int count, number;
            int ch;
        
            clock_t start, end;
            double bubble_time, tree_time;
            long long t;
        
            if (argc != 1) {
                if (argc != 3 || strcmp(argv[1], "--file") != 0) {
                    printf("Использование: %s --file имя_файла\n", argv[0]);
                    break;
                }
        
                fp = fopen(argv[2], "r");
        
                if (fp == NULL) {
                    printf("Не удалось открыть файл\n");
                    break;
                }
        
                while ((ch = getc(fp)) != EOF) {
                    putchar(ch);
                }
        
                if (ferror(fp)) {
                    printf("Ошибка чтения файла\n");
                    fclose(fp);
                    break;
                }
        
                fclose(fp);
        
                break;
            }
        
        
            printf("Введите количество чисел:\n");
        
            if (scanf("%d", &count) != 1 || count <= 0) {
                printf("Некорректное количество чисел\n");
                while (fgets(rest, sizeof(rest), stdin) != NULL) {
                    if (strchr(rest, '\n') != NULL) {
                        break;
                    }
                }
                break;
            }
        
            printf("Введите числа через пробел:\n");
        
            for (int i = 0; i < count; i++) {
                if (scanf("%d", &number) != 1) {
                    printf("Ошибка ввода\n");
                    while (fgets(rest, sizeof(rest), stdin) != NULL) {
                        if (strchr(rest, '\n') != NULL) {
                            break;
                        }
                    }
        
                    while (!is_empty()) {
                        pop_front();
                    }
        
                    failed = 1;
                    break;
                }
        
                push_back(number);
            }
            if (failed) {
                break;
            }
        
        
            fp = fopen("result.txt", "w");
        
            if (fp == NULL) {
                printf("Не удалось открыть файл\n");
        
                while (!is_empty()) {
                    pop_front();
                }
        
                break;
            }
        
            fprintf(fp, "Исходный ряд:\n");
        
            for (int i = 0; i < count; i++) {
                number = pop_front();
                fprintf(fp, "%d ", number);
                push_back(number);
            }
            if (failed) {
                break;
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
                break;
            }
        
            if (fclose(fp) != 0) {
                printf("Ошибка закрытия файла\n");
                break;
            }
        
        
            fp = fopen("result.txt", "r");
        
            if (fp == NULL) {
                printf("Не удалось открыть файл\n");
                break;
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
                    failed = 1;
                    break;
                }
        
                push_back(number);
            }
            if (failed) {
                break;
            }
        
            fclose(fp);
        
        
            fp = fopen("result.txt", "a");
        
            if (fp == NULL) {
                printf("Не удалось открыть файл\n");
        
                while (!is_empty()) {
                    pop_front();
                }
        
                break;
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
        
            t = (long long)(bubble_time * 1000 + 0.5);
        
            if (t == 0) {
                printf("Пузырьковая: время слишком мало для измерения\n");
                fprintf(fp, "Пузырьковая: время слишком мало для измерения\n");
            } else {
                printf("Пузырьковая: %lld,%03lld с\n",
                       t / 1000, t % 1000);
        
                fprintf(fp, "Пузырьковая: %lld,%03lld с\n",
                        t / 1000, t % 1000);
            }
        
        
            t = (long long)(tree_time * 1000 + 0.5);
        
            if (t == 0) {
                printf("Пирамидальная: время слишком мало для измерения\n");
                fprintf(fp, "Пирамидальная: время слишком мало для измерения\n");
            } else {
                printf("Пирамидальная: %lld,%03lld с\n",
                       t / 1000, t % 1000);
        
                fprintf(fp, "Пирамидальная: %lld,%03lld с\n",
                        t / 1000, t % 1000);
            }
        
        
            if (ferror(fp)) {
                printf("Ошибка записи файла\n");
                fclose(fp);
                break;
            }
        
            if (fclose(fp) != 0) {
                printf("Ошибка закрытия файла\n");
                break;
            }
        
            printf("Результаты сохранены в result.txt\n");
        
            break;
        } while (0);

        while (!is_empty()) {
            pop_front();
        }
        if (feof(stdin)) {
            break;
        }

        int repeat;
        while (1) {
            printf("Повторить? 1 — да, 0 — нет: ");
            fflush(stdout);
            int result = scanf("%d", &repeat);
            if (result == EOF) {
                return 0;
            }
            while (fgets(rest, sizeof(rest), stdin) != NULL) {
                if (strchr(rest, '\n') != NULL) {
                    break;
                }
            }
            if (result == 1 && (repeat == 0 || repeat == 1)) {
                break;
            }
            printf("Введите 1 или 0.\n");
        }
        if (repeat == 0) {
            break;
        }
    }
    return 0;
}