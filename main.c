#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "deque.h"
#include "sort.h"

int main(int argc, char *argv[]) {
    FILE *fp;
    char line[256];
    int number;
    char token[10];
    int length, end, too_long;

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

        while (fgets(line, sizeof(line), fp) != NULL) {
            printf("%s", line);
        }

        fclose(fp);
        printf("\n");
    }

    while (1) {
        Deque d1 = {NULL, NULL};
        Deque d2 = {NULL, NULL};

        printf("Введите целые числа через пробел:\n");

        length = 0, end = 0, too_long = 0;

        while (!end) {
            if (fgets(line, sizeof(line), stdin) == NULL) {
                strcpy(line, "\n");
            }

            for (int i = 0; line[i] != '\0'; i++) {
                if (line[i] == ' ' || line[i] == '\n') {
                    if (length > 0) {
                        token[length] = '\0';

                        if (!too_long) {
                            push_back(&d1, atoi(token));
                        }

                        length = 0;
                    }

                    if (line[i] == '\n') {
                        end = 1;
                    }
                } else if (length < 9) {
                    token[length++] = line[i];
                } else {
                    too_long = 1;
                }
            }
        }

        if (too_long || is_empty(&d1)) {
            if (too_long) {
                printf("Пользователь ввёл слишком длинное число\n");
            } else {
                printf("Ошибка ввода\n");
            }

            while (!is_empty(&d1)) {
                pop_front(&d1);
            }
        } else {
            fp = fopen("result.txt", "w");

            if (fp == NULL) {
                printf("Не удалось открыть файл\n");

                while (!is_empty(&d1)) {
                    pop_front(&d1);
                }

                return 1;
            }

            fprintf(fp, "Исходный ряд:\n");
            push_back(&d1, MARK);

            while ((number = pop_front(&d1)) != MARK) {
                fprintf(fp, "%d ", number);
                push_back(&d1, number);
                push_back(&d2, number);
            }

            fprintf(fp, "\n");

            clock_t start = clock();
            bubble_sort(&d1);
            double bubble_time = (double)(clock() - start) / CLOCKS_PER_SEC;

            printf("Пузырьковая сортировка:\n");
            fprintf(fp, "Пузырьковая сортировка:\n");

            while (!is_empty(&d1)) {
                number = pop_front(&d1);
                printf("%d ", number);
                fprintf(fp, "%d ", number);
            }

            printf("\n");
            fprintf(fp, "\n");

            start = clock();
            tree_sort(&d2);
            double tree_time = (double)(clock() - start) / CLOCKS_PER_SEC;

            printf("Пирамидальная сортировка:\n");
            fprintf(fp, "Пирамидальная сортировка:\n");

            while (!is_empty(&d2)) {
                number = pop_front(&d2);
                printf("%d ", number);
                fprintf(fp, "%d ", number);
            }

            printf("\n");
            fprintf(fp, "\n");

            int bubble_ms = (int)(bubble_time * 1000 + 0.5);
            int tree_ms = (int)(tree_time * 1000 + 0.5);

            printf("\nВремя выполнения сортировок:\n");
            fprintf(fp, "\nВремя выполнения сортировок:\n");

            if (bubble_ms == 0) {
                printf("Пузырьковая: время слишком мало для измерения\n");
                fprintf(fp, "Пузырьковая: время слишком мало для измерения\n");
            } else {
                printf("Пузырьковая: %d,%03d с\n",
                       bubble_ms / 1000, bubble_ms % 1000);
                fprintf(fp, "Пузырьковая: %d,%03d с\n",
                        bubble_ms / 1000, bubble_ms % 1000);
            }

            if (tree_ms == 0) {
                printf("Пирамидальная: время слишком мало для измерения\n");
                fprintf(fp, "Пирамидальная: время слишком мало для измерения\n");
            } else {
                printf("Пирамидальная: %d,%03d с\n",
                       tree_ms / 1000, tree_ms % 1000);
                fprintf(fp, "Пирамидальная: %d,%03d с\n",
                        tree_ms / 1000, tree_ms % 1000);
            }

            if (fclose(fp) != 0) {
                printf("Ошибка работы с файлом\n");
                return 1;
            }

            printf("Результаты сохранены в result.txt\n");
        }

        printf("Повторить? 1 — да, 0 — нет:\n");

        while (1) {
            if (fgets(line, sizeof(line), stdin) == NULL) {
                freopen("CONIN$", "r", stdin);

                if (fgets(line, sizeof(line), stdin) == NULL) {
                    return 0;
                }
            }

            if (line[1] == '\n' || line[1] == '\0') {
                if (line[0] == '0') {
                    return 0;
                }

                if (line[0] == '1') {
                    break;
                }
            }

            while (strchr(line, '\n') == NULL &&
                   fgets(line, sizeof(line), stdin) != NULL) {
            }

            printf("Введите 1 или 0:\n");
        }
    }
}