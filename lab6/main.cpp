#include <iostream>

using namespace std;

// Факториал числа (рекурсивно)
long long factorial(int n) {
    if (n <= 1) return 1; // Базовый случай
    return n * factorial(n - 1); // Рекурсивный вызов
}

// Числа Фибоначчи (рекурсивно)
long long fibonacci(int n) {
    if (n <= 1) return n; // F(0)=0, F(1)=1
    return fibonacci(n - 1) + fibonacci(n - 2);
}

// Сумма цифр числа (рекурсивно)
int sumDigits(int n) {
    if (n == 0) return 0;
    return (n % 10) + sumDigits(n / 10);
}

// Степень числа a^n (рекурсивно)
long long power(int a, int n) {
    if (n == 0) return 1; // a^0 = 1
    return a * power(a, n - 1);
}

int main() {
    setlocale(LC_ALL, "Russian");

    cout << "=== 1. Факториал ===\n";
    int n1 = 5;
    cout << n1 << "! = " << factorial(n1) << endl << endl;

    cout << "=== 2. Числа Фибоначчи ===\n";
    int n2 = 10;
    cout << "F(" << n2 << ") = " << fibonacci(n2) << endl << endl;

    cout << "=== 3. Сумма цифр числа ===\n";
    int n3 = 12345;
    cout << "Сумма цифр " << n3 << " = " << sumDigits(n3) << endl << endl;

    cout << "=== 4. Степень числа ===\n";
    int a = 2, n4 = 10;
    cout << a << "^" << n4 << " = " << power(a, n4) << endl;

    return 0;
}