#define _CRT_SECURE_NO_WARNINGS
#include <cstdio>
#include <cmath>
#include <iostream>
#include <iomanip>
#include <cstring>

// Задание 1: Обработка одномерного массива
int processArray(int n, int b1, int q, int inputArr[], int outputArr[]) {
    int cnt = 0;

    // Заполняем массив геометрической прогрессией
    inputArr[0] = b1;
    for (int i = 1; i < n; i++) {
        inputArr[i] = inputArr[i - 1] * q;
    }

    // Обрабатываем массив
    int outputIndex = 0;
    for (int i = 0; i < n; i++) {
        // Подсчет трехзначных чисел
        if (inputArr[i] >= 100 && inputArr[i] <= 999) {
            cnt++;
        }

        // Формируем выходной массив (исключаем элементы, которые делятся на 3 с остатком 1)
        if (inputArr[i] % 3 != 1) {
            outputArr[outputIndex++] = inputArr[i];
        }
    }

    return cnt;
}

// Задание 2: Функции для работы с 2D массивом
void init2DArray(double** arr, int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            arr[i][j] = sqrt(i + j + 1);
        }
    }
}

void print2DArray(double** arr, int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            std::cout << std::fixed << std::setprecision(2) << arr[i][j] << " ";
        }
        std::cout << std::endl;
    }
}

void print1DArray(double* arr, int size) {
    for (int i = 0; i < size; i++) {
        std::cout << std::fixed << std::setprecision(4) << arr[i] << " ";
    }
    std::cout << std::endl;
}

double* convert2Dto1D(double** arr2D, int rows, int cols) {
    double* arr1D = new double[rows * cols];
    int index = 0;

    // Преобразование справа налево и сверху вниз
    for (int i = 0; i < rows; i++) {
        for (int j = cols - 1; j >= 0; j--) {
            arr1D[index++] = arr2D[i][j];
        }
    }

    return arr1D;
}

// Задание 3: Собственная реализация strcat
char* my_strcat(char* dest, const char* src) {
    char* ptr = dest;

    // Находим конец строки dest
    while (*ptr != '\0') {
        ptr++;
    }

    // Копируем src в конец dest
    while (*src != '\0') {
        *ptr = *src;
        ptr++;
        src++;
    }

    // Добавляем завершающий нуль
    *ptr = '\0';

    return dest;
}

int main() {
    // Задание 1
    printf("=== Ex. 1 ===\n");
    const int n = 10;
    int inputArr[n] = { 0 };
    int outputArr[n] = { 0 }; // инициализируем нулями

    int b1, q;
    printf("Enter b1 and q: ");
    int scanResult = scanf("%d %d", &b1, &q);

    // Проверка успешности ввода
    if (scanResult != 2) {
        printf("Data entry error!\n");
        return 1;
    }

    int cnt = processArray(n, b1, q, inputArr, outputArr);

    printf("Source array: [ ");
    for (int i = 0; i < n; i++) {
        printf("%d ", inputArr[i]);
    }
    printf("]\n");

    // Находим реальный размер выходного массива
    int outputSize = 0;
    for (int i = 0; i < n; i++) {
        if (outputArr[i] != 0) {
            outputSize++;
        }
    }

    printf("Output array: [ ");
    for (int i = 0; i < outputSize; i++) {
        printf("%d ", outputArr[i]);
    }
    printf("] cnt = %d\n\n", cnt);

    // Задание 2
    std::cout << "=== Ex. 2 ===" << std::endl;
    const int rows = 4, cols = 4;

    // Создаем 2D массив
    double** arr2D = new double* [rows];
    for (int i = 0; i < rows; i++) {
        arr2D[i] = new double[cols];
    }

    // Инициализируем и выводим 2D массив
    init2DArray(arr2D, rows, cols);
    std::cout << "Two-dimensional array:" << std::endl;
    print2DArray(arr2D, rows, cols);

    // Преобразуем в 1D и выводим
    double* arr1D = convert2Dto1D(arr2D, rows, cols);
    std::cout << "One-dimensional array:" << std::endl << "[ ";
    print1DArray(arr1D, rows * cols);
    std::cout << "]" << std::endl << std::endl;

    // Освобождаем память
    for (int i = 0; i < rows; i++) {
        delete[] arr2D[i];
    }
    delete[] arr2D;
    delete[] arr1D;

    // Задание 3
    printf("=== Ex. 3 ===\n");
    char dest1[50] = "Hello, ";
    char dest2[50] = "Hello, ";
    const char* src = "World!";

    // Стандартная функция
    char* result1 = strcat(dest1, src);
    printf("Standard strcat: %s\n", result1);

    // Наша функция
    char* result2 = my_strcat(dest2, src);
    printf("Our my_strcat: %s\n", result2);

    return 0;
}