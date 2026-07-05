#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>
#include <string.h>

void insertionSort(int arr[], int n) {
    int i, key, j;

    for (i = 1; i < n; i++) {
        key = arr[i];
        j = i - 1;

        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j = j - 1;
        }
        arr[j + 1] = key;
    }
}

// Заполнение массива случайными числами в диапазоне [min, max]
void fillArrayRandom(int arr[], int n, int min, int max) {
    int range = max - min + 1;
    for (int i = 0; i < n; i++) {
        arr[i] = min + rand() % range;
    }
}

// Ручной ввод массива с клавиатуры (с проверкой диапазона)
void fillArrayManual(int arr[], int n, int min, int max) {
    for (int i = 0; i < n; i++) {
        while (1) {
            printf("Элемент [%d]: ", i + 1);
            if (scanf_s("%d", &arr[i]) != 1) {
                // Очистка буфера ввода при некорректном вводе
                while (getchar() != '\n');
                printf("Ошибка: введите целое число!\n");
                continue;
            }
            if (arr[i] < min || arr[i] > max) {
                printf("Ошибка: число должно быть в диапазоне [%d, %d]!\n", min, max);
                continue;
            }
            break;
        }
    }
}

// Вопрос да/нет. Возвращает 1 (да) или 0 (нет)
int askYesNo(const char* question) {
    char buf[16];
    while (1) {
        printf("%s (y/n): ", question);
        if (scanf_s("%15s", buf, (unsigned)sizeof(buf)) != 1) {
            while (getchar() != '\n');
            continue;
        }
        if (strcmp(buf, "да") == 0 || strcmp(buf, "yes") == 0 ||
            strcmp(buf, "y") == 0 || strcmp(buf, "1") == 0) {
            return 1;
        }
        if (strcmp(buf, "нет") == 0 || strcmp(buf, "no") == 0 ||
            strcmp(buf, "n") == 0 || strcmp(buf, "0") == 0) {
            return 0;
        }
        printf("Пожалуйста, введите y (да) или n (нет).\n");
    }
}

// Пауза: ждёт нажатия Enter (с очисткой остатка буфера ввода)
void waitForEnter() {
    int c;
    // Сброс остатка предыдущего ввода до конца строки
    while ((c = getchar()) != '\n' && c != EOF);
    printf("Нажмите Enter для продолжения...");
    getchar();
}

// Вывод массива в виде таблицы (и в консоль, и в файл)
void printTable(FILE* out, const char* title, int arr[], int n) {
    fprintf(out, "%s\n", title);
    fprintf(out, "+--------+--------+\n");
    fprintf(out, "| %-6s | %-6s |\n", "Индекс", "Значе.");
    fprintf(out, "+--------+--------+\n");
    for (int i = 0; i < n; i++) {
        fprintf(out, "| %-6d | %-6d |\n", i + 1, arr[i]);
    }
    fprintf(out, "+--------+--------+\n\n");
}

int main() {
    setlocale(LC_ALL, "Russian");

    int n;

    srand((unsigned int)time(NULL));

    // Выбор количества элементов
    printf("Введите количество элементов массива: ");
    if (scanf_s("%d", &n) != 1 || n <= 0) {
        printf("Ошибка: количество элементов должно быть положительным целым числом!\n");
        return 1;
    }

    // Выбор диапазона чисел
    int min, max;
    printf("Введите минимальное значение диапазона: ");
    if (scanf_s("%d", &min) != 1) {
        printf("Ошибка ввода диапазона!\n");
        return 1;
    }
    printf("Введите максимальное значение диапазона: ");
    if (scanf_s("%d", &max) != 1) {
        printf("Ошибка ввода диапазона!\n");
        return 1;
    }
    if (min > max) {
        printf("Ошибка: минимум не может быть больше максимума!\n");
        return 1;
    }

    // Выбор способа заполнения массива
    int choice;
    printf("\nВыберите способ заполнения массива:\n");
    printf("  1 - ручной ввод с клавиатуры\n");
    printf("  2 - случайное заполнение\n");
    printf("Ваш выбор: ");
    if (scanf_s("%d", &choice) != 1 || (choice != 1 && choice != 2)) {
        printf("Ошибка: нужно выбрать 1 или 2!\n");
        return 1;
    }

    int* arr = (int*)malloc(n * sizeof(int));
    if (arr == NULL) {
        printf("Ошибка выделения памяти!\n");
        return 1;
    }

    if (choice == 1) {
        printf("\nВведите %d элемент(ов) в диапазоне [%d, %d]:\n", n, min, max);
        fillArrayManual(arr, n, min, max);
    }
    else {
        fillArrayRandom(arr, n, min, max);
    }

    // Вопросы: отдельно для каждого действия
    printf("\n");
    int showSource = askYesNo("Вывести исходный массив в консоль?");
    int writeSource = askYesNo("Записать исходный массив в файл source.txt?");
    int showSorted = askYesNo("Вывести отсортированный массив в консоль?");
    int writeSorted = askYesNo("Записать отсортированный массив в файл sorted.txt?");

    // Вывод исходного массива в консоль
    if (showSource) {
        printf("\n========================================\n");
        printf(">>> ИСХОДНЫЙ МАССИВ <<<\n");
        printf("========================================\n\n");
        printTable(stdout, "Исходный массив:", arr, n);
    }

    // Запись исходного массива в файл
    if (writeSource) {
        FILE* fileSource = fopen("source.txt", "w");
        if (fileSource == NULL) {
            printf("Ошибка открытия файла source.txt для записи!\n");
            free(arr);
            return 1;
        }
        printTable(fileSource, "Исходный массив:", arr, n);
        fclose(fileSource);
    }

    // Сортировка с замером времени
    clock_t start = clock();
    insertionSort(arr, n);
    clock_t end = clock();
    double sortTime = (double)(end - start) / CLOCKS_PER_SEC;

    // Вывод отсортированного массива в консоль
    if (showSorted) {
        // Пауза перед второй таблицей, если исходная тоже выводилась
        if (showSource) {
            waitForEnter();
        }

        printf("\n========================================\n");
        printf(">>> ОТСОРТИРОВАННЫЙ МАССИВ <<<\n");
        printf("========================================\n\n");
        printTable(stdout, "Отсортированный массив:", arr, n);
    }

    // Запись отсортированного массива в файл
    if (writeSorted) {
        FILE* fileSorted = fopen("sorted.txt", "w");
        if (fileSorted == NULL) {
            printf("Ошибка открытия файла sorted.txt для записи!\n");
            free(arr);
            return 1;
        }
        printTable(fileSorted, "Отсортированный массив:", arr, n);
        fclose(fileSorted);
    }

    // Сообщения о записанных файлах
    if (writeSource) {
        printf("Исходный массив записан в файл source.txt\n");
    }
    if (writeSorted) {
        printf("Отсортированный массив записан в файл sorted.txt\n");
    }

    printf("Время сортировки массива: %.6f секунд\n", sortTime);

    free(arr);

    return 0;
}
