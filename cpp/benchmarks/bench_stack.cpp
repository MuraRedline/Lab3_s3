#include "stack.h"
#include <chrono>
#include <iomanip>

int main() {
    const int count = 128;
    const int rounds = 100;
    const string value = "test";

    ofstream log("/dev/null");
    if (!log.is_open()) {
        cerr << "Не удалось открыть /dev/null." << endl;
        return 1;
    }

    using Clock = chrono::steady_clock;
    using Nanoseconds = chrono::duration<double, nano>;

    double pushTime = 0;
    double popTime = 0;

    for (int round = 0; round < rounds; round++) {
        Stack stack;

        // Замеряем добавление 128 элементов в пустой стек.
        auto start = Clock::now();
        for (int i = 0; i < count; i++) {
            stack.push(value, log);
        }
        auto finish = Clock::now();
        pushTime += Nanoseconds(finish - start).count();

        // Замеряем извлечение всех 128 элементов с вершины.
        start = Clock::now();
        for (int i = 0; i < count; i++) {
            stack.pop(log);
        }
        finish = Clock::now();
        popTime += Nanoseconds(finish - start).count();
    }

    const int operations = rounds * count;
    cerr << "Вызовов каждого метода: " << operations << endl;
    cerr << fixed << setprecision(1);
    cerr << "push: " << pushTime / operations << " нс/вызов" << endl;
    cerr << "pop:  " << popTime / operations << " нс/вызов" << endl;
}