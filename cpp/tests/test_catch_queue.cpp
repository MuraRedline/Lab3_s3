#include <catch2/catch_test_macros.hpp>
#include "queue.h"
#include <sstream>

TEST_CASE("Queue.QueueFirstInFirstOut") {
    Queue queue;
    ofstream log("build/test-queue.log");
    REQUIRE(log.is_open());

    queue.enqueue("first", log);
    queue.enqueue("second", log);
    queue.printQueue(log);

    queue.dequeue(log); // Должен удалиться first.
    queue.dequeue(log); // Должен удалиться second.
    queue.dequeue(log); // Очередь уже пуста.
    queue.printQueue(log);

    // После полного опустошения в очередь снова можно добавлять.
    queue.enqueue("third", log);
    queue.printQueue(log);
    log.close();

    ifstream result("build/test-queue.log");
    REQUIRE(result.is_open());

    ostringstream actual;
    actual << result.rdbuf();

    const string expected =
        "QPUSH first\n"
        "QPUSH second\n"
        "PRINT: first second \n"
        "QPOP: Removed 'first'\n"
        "QPOP: Removed 'second'\n"
        "QPOP: Error - Queue is empty!\n"
        "PRINT: Queue is empty!\n"
        "QPUSH third\n"
        "PRINT: third \n";

    CHECK(actual.str() == expected);
}