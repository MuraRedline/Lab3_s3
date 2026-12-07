#include <boost/test/unit_test.hpp>
#include "queue.h"
#include <sstream>

BOOST_AUTO_TEST_CASE(queue_first_in_first_out) {
    Queue queue;
    ofstream log("build/test-queue.log");
    BOOST_REQUIRE(log.is_open());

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
    BOOST_REQUIRE(result.is_open());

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

    BOOST_TEST(actual.str() == expected);
}