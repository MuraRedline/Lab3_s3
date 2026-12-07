#include "array.h"
#include <chrono>
#include <iomanip>

int main() {
    const int count = 128;
    const int rounds = 100;
    const string value = "test";
    const string firstIndex = "0";

    using Clock = chrono::steady_clock;
    using Nanoseconds = chrono::duration<double, nano>;

    double addTime = 0;
    double removeTime = 0;

    for (int round = 0; round < rounds; round++) {
        SimpleArray array(count);

        // Замеряем добавление 128 элементов в конец массива.
        auto start = Clock::now();
        for (int i = 0; i < count; i++) {
            array.add(value);
        }
        auto finish = Clock::now();
        addTime += Nanoseconds(finish - start).count();

        // Замеряем удаление первого элемента, пока массив не опустеет.
        start = Clock::now();
        for (int i = 0; i < count; i++) {
            array.removeAtIndex(firstIndex);
        }
        finish = Clock::now();
        removeTime += Nanoseconds(finish - start).count();
    }

    const int operations = rounds * count;
    cerr << "Вызовов каждого метода: " << operations << endl;
    cerr << fixed << setprecision(1);
    cerr << "add в конец: " << addTime / operations << " нс/вызов" << endl;
    cerr << "removeAtIndex(0): " << removeTime / operations << " нс/вызов" << endl;
}