#include <stdio.h>
#include <string.h>
#include <time.h>
#include <stdlib.h>
#include <errno.h>
#include <limits.h>

#include "deque.h"
#include "sort.h"


int read_int(FILE *fp, int *number) {
    char token[128];
    char *end;
    long value;

    if (fscanf(fp, "%127s", token) != 1) {
        return 0;
    }

    if (strlen(token) == sizeof(token) - 1) {
        return 0;
    }

    errno = 0;
    value = strtol(token, &end, 10);

    if (errno == ERANGE || end == token || *end != '\0'
        || value < INT_MIN || value > INT_MAX) {
        return 0;
    }

    *number = (int)value;

    return 1;
}


void clear_input(void) {
    char rest[256];

    while (fgets(rest, sizeof(rest), stdin) != NULL) {
        if (strchr(rest, '\n') != NULL) {
            break;
        }
    }
}


int main(int argc, char *argv[]) {
    FILE *fp;
    int count, number;
    int ch;
    int repeat;
    int failed;
    char token[128];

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

        if (fclose(fp) != 0) {
            printf("Ошибка закрытия файла\n");
            return 1;
        }

        return 0;
    }


    while (1) {
        failed = 0;

        do {



            printf("Введите количество чисел:\n");

            if (!read_int(stdin, &count) || count <= 0) {
                printf("Некорректное количество чисел\n");
                clear_input();
                break;
            }



            printf("Введите числа через пробел:\n");

            for (int i = 0; i < count; i++) {
                if (!read_int(stdin, &number)) {
                    printf("Ошибка ввода\n");

                    clear_input();

                    failed = 1;
                    break;
                }

                push_back(number);
            }

            if (failed) {
                break;
            }

            clear_input();


            fp = fopen("result.txt", "w");

            if (fp == NULL) {
                printf("Не удалось открыть файл\n");
                break;
            }

            fprintf(fp, "Исходный ряд:\n");

            for (int i = 0; i < count; i++) {
                number = pop_front();

                fprintf(fp, "%d ", number);

                push_back(number);
            }

            fprintf(fp, "\n");

            if (ferror(fp)) {
                printf("Ошибка записи файла\n");
                fclose(fp);
                break;
            }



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
                if (!read_int(fp, &number)) {
                    printf("Ошибка чтения числа\n");

                    fclose(fp);

                    failed = 1;
                    break;
                }

                push_back(number);
            }

            if (failed) {
                break;
            }

            if (fclose(fp) != 0) {
                printf("Ошибка закрытия файла\n");
                break;
            }



            fp = fopen("result.txt", "a");

            if (fp == NULL) {
                printf("Не удалось открыть файл\n");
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

        } while (0);



        while (!is_empty()) {
            pop_front();
        }


        if (feof(stdin) || ferror(stdin)) {
            break;
        }



        while (1) {
            printf("Повторить? 1 — да, 0 — нет: ");
            fflush(stdout);

            if (scanf("%127s", token) != 1) {
                return 0;
            }

            clear_input();

            if (strcmp(token, "0") == 0 || strcmp(token, "1") == 0) {
                repeat = token[0] - '0';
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