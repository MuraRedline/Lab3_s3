#pragma once

#include <iostream>
#include <string>
#include <fstream>
using namespace std;

class SimpleArray {
private:
    friend class Snapshot;

    string* data;    // Указатель на массив строк
    int size;        // Текущий размер массива
    int capacity;    // Вместимость массива

public:
    SimpleArray(int cap);  // Конструктор
    ~SimpleArray();        // Деструктор
    SimpleArray(const SimpleArray&) = delete;
    SimpleArray& operator=(const SimpleArray&) = delete;

    // Функции работы с массивом
    void add(const string& value);
    void addAtIndex(const string& index, const string& value);
    void removeAtIndex(const string& index);
    void getItem(const string& index) const;
    void replaceItem(const string& index, const string& value);
    void printArray() const;
    void getLength() const;
};
