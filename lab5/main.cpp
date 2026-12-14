#include <iostream>
#include <stack>
#include <queue>
#include <deque>
#include <string>
#include <vector>
#include <cctype>

using namespace std;

// Стек — проверка скобок
bool checkBrackets(const string& expr) {
    stack<char> s;
    
    for (char c : expr) {
        if (c == '(' || c == '[' || c == '{') {
            s.push(c); // Открывающую скобку кладем в стек
        } 
        else if (c == ')' || c == ']' || c == '}') {
            // Если стек пуст — закрывающая скобка лишняя
            if (s.empty()) return false;
            
            char top = s.top();
            s.pop();
            
            // Проверяем соответствие скобок
            if ((c == ')' && top != '(') ||
                (c == ']' && top != '[') ||
                (c == '}' && top != '{')) {
                return false;
            }
        }
    }
    // Если стек пуст — все скобки закрыты правильно
    return s.empty();
}

// Очередь — симуляция обслуживания в банке
void bankQueueSimulation() {
    queue<string> clients;
    int n;
    cout << "Сколько клиентов пришло в банк? ";
    cin >> n;
    cin.ignore(); // Очистка буфера после ввода числа

    for (int i = 0; i < n; i++) {
        string name;
        cout << "Введите имя клиента №" << i + 1 << ": ";
        getline(cin, name);
        clients.push(name); // Клиент встает в очередь
    }

    cout << "\n--- Начало обслуживания ---\n";
    int clientNumber = 1;
    while (!clients.empty()) {
        cout << "Обслуживается " << clientNumber++ << "-й клиент: " 
             << clients.front() << endl;
        clients.pop(); // Клиент обслужен, уходит из очереди
    }
    cout << "Все клиенты обслужены!\n";
}

// Дек — проверка на палиндром
bool isPalindrome(const string& str) {
    deque<char> d;
    
    // Кладем в дек только буквы/цифры в нижнем регистре
    for (char c : str) {
        if (isalnum(c)) {
            d.push_back(tolower(c));
        }
    }

    // Сравниваем символы с начала и с конца
    while (d.size() > 1) {
        if (d.front() != d.back()) {
            return false;
        }
        d.pop_front();
        d.pop_back();
    }
    return true;
}

// Приоритетная очередь — K наибольших элементов
vector<int> findKLargest(const vector<int>& arr, int k) {
    // Используем min-heap размера K (в C++ по умолчанию max-heap, 
    // поэтому используем greater<int>)
    priority_queue<int, vector<int>, greater<int>> pq;

    for (int x : arr) {
        pq.push(x);
        // Если в очереди больше K элементов, удаляем самый маленький
        if (pq.size() > k) {
            pq.pop();
        }
    }

    // Извлекаем оставшиеся K наибольших элементов
    vector<int> result;
    while (!pq.empty()) {
        result.push_back(pq.top());
        pq.pop();
    }
    return result;
}

// тестирование всех заданий
int main() {
    setlocale(LC_ALL, "Russian");

    // --- Тест 1: Скобки ---
    cout << "=== 1. Проверка скобок ===\n";
    cout << "([{}]): " << (checkBrackets("([{}])") ? "Верно" : "Ошибка") << endl;
    cout << "([)]:   " << (checkBrackets("([)]")   ? "Верно" : "Ошибка") << endl;
    cout << "{[]()}(): " << (checkBrackets("{[]()}()") ? "Верно" : "Ошибка") << endl;
    cout << endl;

    // --- Тест 2: Банк ---
    cout << "=== 2. Очередь в банке ===\n";
    bankQueueSimulation();
    cout << endl;

    // --- Тест 3: Палиндром ---
    cout << "=== 3. Палиндром (Дек) ===\n";
    string s1 = "А роза упала на лапу Азора";
    string s2 = "Привет мир";
    cout << "\"" << s1 << "\" -> " << (isPalindrome(s1) ? "Палиндром" : "Не палиндром") << endl;
    cout << "\"" << s2 << "\" -> " << (isPalindrome(s2) ? "Палиндром" : "Не палиндром") << endl;
    cout << endl;

    // --- Тест 4: K наибольших ---
    cout << "=== 4. K наибольших элементов ===\n";
    vector<int> arr = {5, 1, 9, 3, 7, 8, 2};
    int k = 3;
    vector<int> topK = findKLargest(arr, k);
    
    cout << "Массив: ";
    for (int x : arr) cout << x << " ";
    cout << "\nТоп " << k << " наибольших: ";
    for (int x : topK) cout << x << " ";
    cout << endl;

    return 0;
}