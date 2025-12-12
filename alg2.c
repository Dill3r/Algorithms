#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000

//СОРТИРОВКА ВСТАВКАМИ
void insertionSort(int arr[], int n) {
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

//ВСПОМОГАТЕЛЬНЫЕ ФУНКЦИИ HEAPSORT
void heapify(int arr[], int n, int i) {
    int largest = i;      
    int left = 2 * i + 1; 
    int right = 2 * i + 2;

    if (left < n && arr[left] > arr[largest])
        largest = left;

    if (right < n && arr[right] > arr[largest])
        largest = right;

    if (largest != i) {
        int temp = arr[i];
        arr[i] = arr[largest];
        arr[largest] = temp;

        heapify(arr, n, largest);
    }
}
//HEAPSORT
void heapSort(int arr[], int n) {
    for (int i = n / 2 - 1; i >= 0; i--)
        heapify(arr, n, i);

    for (int i = n - 1; i >= 0; i--) {
        int temp = arr[0];
        arr[0] = arr[i];
        arr[i] = temp;

        heapify(arr, i, 0);
    }
}

void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n");
}

void generateRandomArray(int arr[], int n) {
    for (int i = 0; i < n; i++)
        arr[i] = rand() % 100; 
}



//ГЛАВНАЯ ПРОГРАММА
int main() {
    srand(time(NULL));

    int arr[MAX_SIZE];
    int n;
    int choice, inputType;

    printf("Выберите метод сортировки:\n");
    printf("1 - Сортировка вставками\n");
    printf("2 - Пирамидальная сортировка (HeapSort)\n");
    scanf("%d", &choice);

    printf("Выберите способ задания массива:\n");
    printf("1 - Ввести вручную\n");
    printf("2 - Сгенерировать случайно\n");
    scanf("%d", &inputType);

    if (inputType == 1) {
        printf("Введите размер массива: ");
        scanf("%d", &n);
        printf("Введите элементы массива:\n");
        for (int i = 0; i < n; i++)
            scanf("%d", &arr[i]);
    }
    else if (inputType == 2) {
        printf("Введите размер массива: ");
        scanf("%d", &n);
        generateRandomArray(arr, n);
        printf("Сгенерированный массив:\n");
        printArray(arr, n);
    }

    else {
        printf("Неверный выбор!\n");
        return 1;
    }

    if (choice == 1)
        insertionSort(arr, n);
    else if (choice == 2)
        heapSort(arr, n);
    else {
        printf("Неверный выбор сортировки!\n");
        return 1;
    }

    printf("\nОтсортированный массив:\n");
    printArray(arr, n);

    return 0;
}

