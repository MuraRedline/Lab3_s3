#include "DataName.h"

// Поиск структуры по типу и имени
DataName* findData(DataName* data, char type, const string& name) {
    while (data) {
        if (data->type == type && data->name == name) {
            return data;
        }
        data = data->next;
    }
    return nullptr;
}

// Создание новой структуры и добавление ее в список имен
DataName* addData(DataName*& data, char type, const string& name) {
    DataName* newData = new DataName{};
    newData->name = name;
    newData->type = type;
    if (type == 'A') newData->array = new SimpleArray(10);
    if (type == 'H') newData->hash = new HashTable(10);
    newData->next = data;
    data = newData;
    return newData;
}

// Освобождение всех именованных структур при завершении программы
void deleteData(DataName*& data) {
    while (data) {
        DataName* current = data;
        data = data->next;
        delete current->array;
        delete current->hash;
        delete current;
    }
}
