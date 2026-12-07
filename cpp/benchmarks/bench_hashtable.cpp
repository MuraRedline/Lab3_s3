
#include "hashtable.h"
#include <chrono>
#include <iomanip>

int main() {
    const int tableSize = 256;
    const int keyCount = 128;
    const int rounds = 100;

    // Готовим ключи заранее, чтобы создание строк не входило в замер.
    string keys[keyCount];
    for (int i = 0; i < keyCount; i++) {
        keys[i] = "key" + to_string(i);
    }
    const string value = "test";

    // Методы таблицы требуют поток для журнала.
    ofstream log("/dev/null");
    if (!log.is_open()) {
        cerr << "Не удалось открыть /dev/null." << endl;
        return 1;
    }

    using Clock = chrono::steady_clock;
    using Nanoseconds = chrono::duration<double, nano>;

    double setTime = 0;
    double getTime = 0;
    double delTime = 0;

    for (int round = 0; round < rounds; round++) {
        HashTable table(tableSize);

        auto start = Clock::now();
        for (int i = 0; i < keyCount; i++) {
            table.HSET(keys[i], value, log);
        }
        auto finish = Clock::now();
        setTime += Nanoseconds(finish - start).count();

        start = Clock::now();
        for (int i = 0; i < keyCount; i++) {
            table.HGET(keys[i], log);
        }
        finish = Clock::now();
        getTime += Nanoseconds(finish - start).count();

        start = Clock::now();
        for (int i = 0; i < keyCount; i++) {
            table.HDEL(keys[i], log);
        }
        finish = Clock::now();
        delTime += Nanoseconds(finish - start).count();
    }

    const int operations = rounds * keyCount;
    cerr << fixed << setprecision(1);
    cerr << "Вызовов каждого метода: " << operations << endl;
    cerr << "HSET, вставка: " << setTime / operations << " нс/операцию" << endl;
    cerr << "HGET, поиск: " << getTime / operations << " нс/операцию" << endl;
    cerr << "HDEL, удаление: " << delTime / operations << " нс/операцию" << endl;
}