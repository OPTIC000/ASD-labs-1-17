#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <chrono>
#include <algorithm>
#include <windows.h>

using namespace std;

// 1. QuickSort: опорный элемент — ПЕРВЫЙ
int partitionFirst(vector<int>& arr, int low, int high) {
    int pivot = arr[low];
    int i = low + 1;
    for (int j = low + 1; j <= high; j++) {
        if (arr[j] < pivot) {
            swap(arr[i], arr[j]);
            i++;
        }
    }
    swap(arr[low], arr[i - 1]);
    return i - 1;
}

void quickSortFirst(vector<int>& arr, int low, int high) {
    if (low < high) {
        int pi = partitionFirst(arr, low, high);
        quickSortFirst(arr, low, pi - 1);
        quickSortFirst(arr, pi + 1, high);
    }
}

// 2. QuickSort: опорный элемент — ПОСЛЕДНИЙ
int partitionLast(vector<int>& arr, int low, int high) {
    int pivot = arr[high];
    int i = low - 1;
    for (int j = low; j < high; j++) {
        if (arr[j] < pivot) {
            i++;
            swap(arr[i], arr[j]);
        }
    }
    swap(arr[i + 1], arr[high]);
    return i + 1;
}

void quickSortLast(vector<int>& arr, int low, int high) {
    if (low < high) {
        int pi = partitionLast(arr, low, high);
        quickSortLast(arr, low, pi - 1);
        quickSortLast(arr, pi + 1, high);
    }
}

// 3. QuickSort: опорный элемент — СРЕДНИЙ
int partitionMiddle(vector<int>& arr, int low, int high) {
    int mid = low + (high - low) / 2;
    int pivot = arr[mid];
    
    // Перемещаем средний элемент в конец для удобства
    swap(arr[mid], arr[high]);
    
    int i = low - 1;
    for (int j = low; j < high; j++) {
        if (arr[j] < pivot) {
            i++;
            swap(arr[i], arr[j]);
        }
    }
    swap(arr[i + 1], arr[high]);
    return i + 1;
}

void quickSortMiddle(vector<int>& arr, int low, int high) {
    if (low < high) {
        int pi = partitionMiddle(arr, low, high);
        quickSortMiddle(arr, low, pi - 1);
        quickSortMiddle(arr, pi + 1, high);
    }
}

// Генерация случайного массива
vector<int> generateRandomArray(int size) {
    vector<int> arr(size);
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100000;
    }
    return arr;
}

// Замер времени
template <typename Func>
double measureTime(Func sortFunc, vector<int> arr) {
    auto start = chrono::high_resolution_clock::now();
    sortFunc(arr, 0, arr.size() - 1);
    auto end = chrono::high_resolution_clock::now();
    chrono::duration<double, milli> duration = end - start;
    return duration.count();
}

int main() {
    setlocale(LC_ALL, "Russian");
    srand(time(0));

    int sizes[] = {1000, 5000, 10000, 50000};

    cout << "=== Сравнение QuickSort (3 варианта выбора опорного элемента) ===\n\n";
    cout << "Размер\t\tПервый\t\tПоследний\tСредний\n";
    cout << "--------------------------------------------------------\n";

    for (int size : sizes) {
        vector<int> baseArray = generateRandomArray(size);

        double tFirst  = measureTime(quickSortFirst, baseArray);
        double tLast   = measureTime(quickSortLast, baseArray);
        double tMiddle = measureTime(quickSortMiddle, baseArray);

        cout << size << "\t\t"
             << tFirst << "\t\t"
             << tLast << "\t\t"
             << tMiddle << "\n";
    }

    return 0;
}