#include "array.h"

// Конструктор массива
SimpleArray::SimpleArray(int cap) {
    capacity = cap;
    size = 0;
    data = new string[capacity]; // Заменено на строки
}

// Деструктор массива
SimpleArray::~SimpleArray() {
    delete[] data;
}

// Функции для работы с массивом

// Добавление элемента в конец массива
void SimpleArray::add(const string& value) {
    if (size == capacity) {
        cout << "Ошибка: Массив заполнен!" << endl;
        return;
    }
    data[size++] = value;
    cout << "Добавлено: " << value << endl;
}

// Добавление элемента по строковому индексу
void SimpleArray::addAtIndex(const string& index, const string& value) {
    int idx = stoi(index); // Преобразуем строку в число
    if (idx < 0 || idx > size) {
        cout << "Ошибка: Индекс вне диапазона!" << endl;
        return;
    }
    if (size == capacity) {
        cout << "Ошибка: Массив заполнен!" << endl;
        return;
    }
    for (int i = size; i > idx; i--) {
        data[i] = data[i - 1];
    }
    data[idx] = value;
    size++;
    cout << "Добавлено " << value << " на индекс " << index << endl;
}

// Удаление элемента по строковому индексу
void SimpleArray::removeAtIndex(const string& index) {
    int idx = stoi(index);
    if (idx < 0 || idx >= size) {
        cout << "Ошибка: Индекс вне диапазона!" << endl;
        return;
    }
    for (int i = idx; i < size - 1; i++) {
        data[i] = data[i + 1];
    }
    size--;
    cout << "Удалён элемент на индексе: " << index << endl;
}

// Получение элемента по строковому индексу
void SimpleArray::getItem(const string& index) const {
    int idx = stoi(index);
    if (idx < 0 || idx >= size) {
        cout << "Ошибка: Индекс вне диапазона!" << endl;
        return;
    }
    cout << "Элемент на индексе " << index << ": " << data[idx] << endl;
}

// Замена элемента по строковому индексу
void SimpleArray::replaceItem(const string& index, const string& value) {
    int idx = stoi(index);
    if (idx < 0 || idx >= size) {
        cout << "Ошибка: Индекс вне диапазона!" << endl;
        return;
    }
    data[idx] = value;
    cout << "Элемент на индексе " << index << " заменён на " << value << endl;
}

// Вывод всех элементов массива
void SimpleArray::printArray() const {
    if (size == 0) {
        cout << "Массив пуст!" << endl;
        return;
    }
    cout << "Массив: ";
    for (int i = 0; i < size; i++) {
        cout << data[i] << " ";
    }
    cout << endl;
}

// Получение текущего размера массива
void SimpleArray::getLength() const {
    cout << "Текущий размер массива: " << size << endl;
}
