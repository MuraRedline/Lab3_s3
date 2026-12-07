#include "list.h"

// Добавление элемента в голову списка
// Создает новый узел и вставляет его в начало списка
void List::listInsertHead(const string& value, ofstream& outFile, const string& operation) {
    ListNode* newNode = new ListNode{value, head}; // Создаем новый узел
    head = newNode; // Новый узел становится головой
    outFile << operation << " " << value << endl; // Логируем операцию
    cout << "Элемент '" << value << "' добавлен в список (в голову)." << endl;
}

// Добавление элемента в хвост списка
// Создает новый узел и вставляет его в конец списка
void List::listInsertTail(const string& value, ofstream& outFile, const string& operation) {
    ListNode* newNode = new ListNode{value, nullptr}; // Создаем новый узел
    if (!head) { // Если список пуст
        head = newNode; // Новый узел становится головой
    } else {
        ListNode* current = head;
        while (current->next) { // Находим последний узел
            current = current->next;
        }
        current->next = newNode; // Привязываем новый узел к концу списка
    }
    cout << "Элемент '" << value << "' добавлен в список (в хвост)." << endl;
}

// Добавление элемента перед первым узлом с заданным значением
void List::listInsertBefore(const string& target, const string& value, ofstream& outFile) {
    ListNode* current = head;
    ListNode* previous = nullptr;
    while (current && current->value != target) {
        previous = current;
        current = current->next;
    }
    if (!head) {
        cout << "Список пуст!" << endl;
        return;
    }
    if (!current) {
        cout << "Элемент '" << target << "' не найден." << endl;
        return;
    }
    ListNode* newNode = new ListNode{value, current};
    if (previous) {
        previous->next = newNode; // Вставляем между двумя узлами
    } else{
        head = newNode; // Вставляем перед головой списка
    } 
    cout << "Элемент '" << value << "' добавлен перед '" << target << "'." << endl;
}

// Добавление элемента после первого узла с заданным значением
void List::listInsertAfter(const string& target, const string& value, ofstream& outFile) {
    ListNode* current = head;
    while (current && current->value != target) {
        current = current->next;
    }
    if (!head) {
        cout << "Список пуст!" << endl;
        return;
    }
    if (!current) {
        cout << "Элемент '" << target << "' не найден." << endl;
        return;
    }
    ListNode* newNode = new ListNode{value, current->next};
    current->next = newNode; // Связываем найденный узел с новым
    cout << "Элемент '" << value << "' добавлен после '" << target << "'." << endl;
}

// Удаление узла перед первым элементом с заданным значением
void List::listDeleteBefore(const string& target, ofstream& outFile) {
    ListNode* current = head;
    ListNode* previous = nullptr;
    ListNode* beforePrevious = nullptr;
    while (current && current->value != target) {
        beforePrevious = previous;
        previous = current;
        current = current->next;
    }
    if (!head) {
        cout << "Список пуст!" << endl;
        return;
    }
    if (!current) {
        cout << "Элемент '" << target << "' не найден." << endl;
        return;
    }
    if (!previous) {
        cout << "Перед элементом '" << target << "' нет узла." << endl;
        return;
    }
    if (beforePrevious){
       beforePrevious->next = current; 
    } 
    else {
        head = current; // Удаляемый узел был головой
    }
    cout << "Элемент '" << previous->value << "' перед '" << target << "' удалён." << endl;
    delete previous;
}

// Удаление узла после первого элемента с заданным значением
void List::listDeleteAfter(const string& target, ofstream& outFile) {
    ListNode* current = head;
    while (current && current->value != target) {
        current = current->next;
    }
    if (!head) {
        cout << "Список пуст!" << endl;
        return;
    }
    if (!current) {
        cout << "Элемент '" << target << "' не найден." << endl;
        return;
    }
    if (!current->next) {
        cout << "После элемента '" << target << "' нет узла." << endl;
        return;
    }
    ListNode* temp = current->next;
    current->next = temp->next;
    cout << "Элемент '" << temp->value << "' после '" << target << "' удалён." << endl;
    delete temp;
}

// Удаление элемента по значению
// Находит узел с указанным значением и удаляет его
void List::listDelete(const string& value, ofstream& outFile) {
    if (!head) { // Если список пуст
        cout << "Список пуст! Нечего удалять." << endl;
        return;
    }

    if (head->value == value) { // Если удаляемый элемент находится в голове
        ListNode* temp = head; // Сохраняем текущую голову
        head = head->next; // Перемещаем голову на следующий узел
        delete temp; // Удаляем старую голову
        cout << "Элемент '" << value << "' удалён." << endl;
        return;
    }

    ListNode* current = head;
    while (current->next && current->next->value != value) { // Ищем узел перед удаляемым
        current = current->next;
    }

    if (current->next) { // Если элемент найден
        ListNode* temp = current->next; // Сохраняем удаляемый узел
        current->next = current->next->next; // Пропускаем удаляемый узел
        delete temp; // Удаляем узел
        cout << "Элемент '" << value << "' удалён." << endl;
    } else {
        cout << "Элемент '" << value << "' не найден." << endl;
    }
}

// Удаление элемента из начала списка
// Удаляет первый элемент списка
void List::listDeleteHead(ofstream& outFile) {
    if (!head) { // Если список пуст
        cout << "Список пуст! Нечего удалять." << endl;
        return;
    }

    ListNode* temp = head; // Сохраняем текущую голову
    head = head->next; // Перемещаем голову на следующий узел
    cout << "Элемент '" << temp->value << "' удалён из начала списка." << endl;
    delete temp; // Удаляем старую голову
}

// Удаление элемента из конца списка
// Удаляет последний элемент списка
void List::listDeleteEnd(ofstream& outFile) {
    if (!head) { // Если список пуст
        cout << "Список пуст! Нечего удалять." << endl;
        return;
    }

    if (!head->next) { // Если в списке только один элемент
        cout << "Элемент '" << head->value << "' удалён из конца списка." << endl;
        delete head; // Удаляем голову
        head = nullptr; // Сбрасываем указатель головы
        return;
    }

    ListNode* current = head;
    while (current->next->next) { // Находим предпоследний элемент
        current = current->next;
    }

    cout << "Элемент '" << current->next->value << "' удалён из конца списка." << endl;
    delete current->next; // Удаляем последний элемент
    current->next = nullptr; // Сбрасываем указатель последнего элемента
}

// Поиск элемента
// Ищет элемент в списке и выводит результат
void List::listGet(const string& value, ofstream& outFile) {
    ListNode* head = this->head;
    while (head) { // Перебираем элементы списка
        if (head->value == value) { // Если найдено совпадение
            cout << "Число '" << value << "' найдено." << endl;
            return;
        }
        head = head->next; // Переходим к следующему узлу
    }
    cout << "Число '" << value << "' не найдено." << endl;
}

// Печать содержимого списка
// Выводит все элементы списка
void List::listPrint(ofstream& outFile, const string& operation) {
    ListNode* head = this->head;
    if (!head) { // Если список пуст
        cout << "Список пуст!" << endl;
        return;
    }

    cout << "Содержимое списка: ";
    outFile << operation << ": ";
    while (head) { // Перебираем элементы списка
        cout << head->value << " ";
        outFile << head->value << " ";
        head = head->next; // Переходим к следующему узлу
    }
    cout << endl;
    outFile << endl;
}

List::~List() {
    while (head) {
        ListNode* node = head;
        head = node->next;
        delete node;
    }
}
