#include "queue.h"
#include <chrono>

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

    double enqueueTime = 0;
    double dequeueTime = 0;

    for (int round = 0; round < rounds; round++) {
        Queue queue;

        // Сначала замеряем добавление в пустую очередь.
        auto start = Clock::now();
        for (int i = 0; i < count; i++) {
            queue.enqueue(value, log);
        }
        auto finish = Clock::now();
        enqueueTime += Nanoseconds(finish - start).count();

        // Теперь в очереди есть 128 элементов, которые можно извлечь.
        start = Clock::now();
        for (int i = 0; i < count; i++) {
            queue.dequeue(log);
        }
        finish = Clock::now();
        dequeueTime += Nanoseconds(finish - start).count();
    }

    const int operations = rounds * count;
    cerr << "enqueue: " << enqueueTime / operations << " нс/вызов" << endl;
    cerr << "dequeue: " << dequeueTime / operations << " нс/вызов" << endl;
}