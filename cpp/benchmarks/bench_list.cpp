#include "list.h"
#include <chrono>
#include <iomanip>

int main() {
    const int count = 128;
    const int rounds = 100;
    const string value = "test";
    const string operation = "LPUSH";

    ofstream log("/dev/null");
    if (!log.is_open()) {
        cerr << "Не удалось открыть /dev/null." << endl;
        return 1;
    }

    using Clock = chrono::steady_clock;
    using Nanoseconds = chrono::duration<double, nano>;

    double insertTime = 0;
    double deleteTime = 0;

    for (int round = 0; round < rounds; round++) {
        List list;

        // Замеряем вставку 128 элементов в голову списка.
        auto start = Clock::now();
        for (int i = 0; i < count; i++) {
            list.listInsertHead(value, log, operation);
        }
        auto finish = Clock::now();
        insertTime += Nanoseconds(finish - start).count();

        // Замеряем удаление этих 128 элементов из головы списка.
        start = Clock::now();
        for (int i = 0; i < count; i++) {
            list.listDeleteHead(log);
        }
        finish = Clock::now();
        deleteTime += Nanoseconds(finish - start).count();
    }

    const int operations = rounds * count;
    cerr << "Вызовов каждого метода: " << operations << endl;
    cerr << fixed << setprecision(1);
    cerr << "listInsertHead: " << insertTime / operations << " нс/вызов" << endl;
    cerr << "listDeleteHead: " << deleteTime / operations << " нс/вызов" << endl;
}