#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <chrono>
#include <algorithm>

using namespace std;

// 1. Пузырьковая сортировка (Bubble Sort)
void bubbleSort(vector<int>& arr) {
    int n = arr.size();
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
            }
        }
    }
}

// 2. Сортировка вставками (Insertion Sort)
void insertionSort(vector<int>& arr) {
    int n = arr.size();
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

// 3. Сортировка выбором (Selection Sort)
void selectionSort(vector<int>& arr) {
    int n = arr.size();
    for (int i = 0; i < n - 1; i++) {
        int minIndex = i;
        for (int j = i + 1; j < n; j++) {
            if (arr[j] < arr[minIndex]) {
                minIndex = j;
            }
        }
        swap(arr[i], arr[minIndex]);
    }
}

// Генерация случайного массива
vector<int> generateRandomArray(int size) {
    vector<int> arr(size);
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100000; // числа от 0 до 99999
    }
    return arr;
}

// Замер времени сортировки
template <typename Func>
double measureTime(Func sortFunc, vector<int> arr) {
    auto start = chrono::high_resolution_clock::now();
    sortFunc(arr);
    auto end = chrono::high_resolution_clock::now();
    chrono::duration<double, milli> duration = end - start;
    return duration.count();
}

int main() {

    srand(time(0)); // Инициализация генератора случайных чисел

    int sizes[] = {1000, 5000, 10000}; // Размеры массивов для теста

    cout << "=== Сравнение производительности сортировок ===\n\n";
    cout << "Размер\t\tПузырьковая\tВставками\tВыбором\n";
    cout << "----------------------------------------------------\n";

    for (int size : sizes) {
        vector<int> baseArray = generateRandomArray(size);

        double timeBubble = measureTime(bubbleSort, baseArray);
        double timeInsertion = measureTime(insertionSort, baseArray);
        double timeSelection = measureTime(selectionSort, baseArray);

        cout << size << "\t\t"
             << timeBubble << " мс\t\t"
             << timeInsertion << " мс\t\t"
             << timeSelection << " мс\n";
    }

    return 0;
}