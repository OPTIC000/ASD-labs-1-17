#include <iostream>

using namespace std;

// Двусвязный список
struct Node {
    int data;
    Node* next;
    Node* prev;
    
    Node(int value) : data(value), next(nullptr), prev(nullptr) {}
};

class DoublyLinkedList {
private:
    Node* head; // Указатель на начало списка
    Node* tail; // Указатель на конец списка

public:
    // Конструктор
    DoublyLinkedList() : head(nullptr), tail(nullptr) {}

    // Деструктор (очистка памяти)
    ~DoublyLinkedList() {
        while (head != nullptr) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
    }

    // Добавление элемента в конец списка
    void pushBack(int value) {
        Node* newNode = new Node(value);
        if (head == nullptr) {
            head = tail = newNode;
        } else {
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }
    }

    // Метод reverse() - разворот списка
    void reverse() {
        Node* current = head;
        Node* temp = nullptr;

        // Меняем местами указатели next и prev у каждого узла
        while (current != nullptr) {
            temp = current->prev;
            current->prev = current->next;
            current->next = temp;
            current = current->prev; // Переходим к следующему узлу (бывшему prev)
        }

        // Меняем местами head и tail
        temp = head;
        head = tail;
        tail = temp;
    }

    // Вывод списка на экран
    void print() {
        Node* current = head;
        while (current != nullptr) {
            cout << current->data << " ";
            current = current->next;
        }
        cout << endl;
    }
};

int main() {
    DoublyLinkedList list;

    // Заполняем список
    list.pushBack(1);
    list.pushBack(2);
    list.pushBack(3);
    list.pushBack(4);
    list.pushBack(5);

    cout << "Исходный список: ";
    list.print();

    // Разворачиваем список
    list.reverse();

    cout << "После reverse(): ";
    list.print();

    return 0;
}