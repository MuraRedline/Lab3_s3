#include "tree.h"
#include <chrono>
#include <iomanip>

int main() {
    const int count = 127;
    const int rounds = 100;

    // Получаем все числа от 0 до 126 по одному разу, в другом порядке.
    int values[count];
    for (int i = 0; i < count; i++) {
        values[i] = (i * 37) % count;
    }

    ofstream log("/dev/null");
    if (!log.is_open()) {
        cerr << "Не удалось открыть /dev/null." << endl;
        return 1;
    }

    using Clock = chrono::steady_clock;
    using Nanoseconds = chrono::duration<double, nano>;

    double addTime = 0;
    double searchTime = 0;

    for (int round = 0; round < rounds; round++) {
        Tree tree;

        // Замеряем вставку 127 значений в пустое дерево.
        auto start = Clock::now();
        for (int i = 0; i < count; i++) {
            tree.addTree(values[i], log);
        }
        auto finish = Clock::now();
        addTime += Nanoseconds(finish - start).count();

        // Замеряем поиск каждого из уже добавленных значений.
        start = Clock::now();
        for (int i = 0; i < count; i++) {
            tree.searchTree(values[i], log);
        }
        finish = Clock::now();
        searchTime += Nanoseconds(finish - start).count();
    }

    const int operations = rounds * count;
    cerr << "Вызовов каждого метода: " << operations << endl;
    cerr << fixed << setprecision(1);
    cerr << "addTree:    " << addTime / operations << " нс/вызов" << endl;
    cerr << "searchTree: " << searchTime / operations << " нс/вызов" << endl;
}