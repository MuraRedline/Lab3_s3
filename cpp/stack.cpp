#include "stack.h"

// Добавление элемента в стек
// Создает новый узел и помещает его на вершину стека
void Stack::push(const string& value, ofstream& outFile) {
    StackNode* newNode = new StackNode{value, top}; // Создаем новый узел и связываем его с текущей вершиной
    top = newNode; // Новый узел становится вершиной стека

    // Запись действия в файл
    outFile << "SPUSH " << value << endl;
    cout << "Элемент '" << value << "' добавлен в стек." << endl;
}

// Удаление элемента из стека
// Удаляет узел с вершины стека и освобождает память
void Stack::pop(ofstream& outFile) {
    if (top == nullptr) { // Проверяем, пуст ли стек
        outFile << "SPOP: Error - Stack is empty!" << endl;
        cout << "Стек пуст! Нечего удалять." << endl;
        return;
    }

    StackNode* temp = top; // Сохраняем текущую вершину стека
    string removedValue = temp->value; // Сохраняем значение удаляемого узла
    top = top->next; // Перемещаем вершину на следующий узел
    delete temp; // Удаляем старую вершину

    // Запись действия в файл
    outFile << "SPOP: Removed '" << removedValue << "'" << endl;
    cout << "Удален элемент: '" << removedValue << "'" << endl;
}

// Печать содержимого стека
// Выводит все элементы стека, начиная с вершины
void Stack::printStack(ofstream& outFile) const {
    if (top == nullptr) { // Проверяем, пуст ли стек
        outFile << "PRINT: Stack is empty!" << endl;
        cout << "Стек пуст!" << endl;
        return;
    }

    // Печать содержимого стека
    cout << "Содержимое стека: ";
    outFile << "PRINT: ";
    StackNode* current = top; // Начинаем с вершины стека
    while (current != nullptr) { // Перебираем узлы стека
        cout << current->value << " "; // Печатаем значение узла
        outFile << current->value << " "; // Записываем значение узла в файл
        current = current->next; // Переходим к следующему узлу
    }
    cout << endl;
    outFile << endl;
}

Stack::~Stack() {
    while (top) {
        StackNode* node = top;
        top = node->next;
        delete node;
    }
}
