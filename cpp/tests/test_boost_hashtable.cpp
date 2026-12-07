#define BOOST_TEST_MODULE LR3
#include <boost/test/included/unit_test.hpp>
#include "hashtable.h"

BOOST_AUTO_TEST_CASE(hash_add_apdate_delete){
    HashTable Table(10);
    ofstream log("build/test-hash.log");

    BOOST_REQUIRE(log.is_open());

    Table.HSET("book", "one", log);
    BOOST_TEST(Table.HGET("book", log) == "one");

    Table.HSET("book", "two", log);
    BOOST_TEST(Table.HGET("book", log) == "two");

    Table.HDEL("book", log);
    BOOST_TEST(Table.HGET("book", log).empty());
}

BOOST_AUTO_TEST_CASE(hash_collision) {
    HashTable table(10);
    ofstream log("/dev/null");

    // У ключей "a" и "k" одинаковый начальный индекс при размере 10.
    table.HSET("a", "first", log);
    table.HSET("k", "second", log);

    BOOST_TEST(table.HGET("a", log) == "first");
    BOOST_TEST(table.HGET("k", log) == "second");

    // Удаление одного ключа не должно мешать поиску другого.
    table.HDEL("a", log);
    BOOST_TEST(table.HGET("k", log) == "second");
}
BOOST_AUTO_TEST_CASE(hash_print) {
    HashTable table(10);
    ofstream log("build/test-hash-print.log");
    BOOST_REQUIRE(log.is_open());

    table.HSET("book", "one", log);

    // Запоминаем, где в журнале начинается вывод PRINT.
    const auto printStart = log.tellp();
    table.PRINT(log);
    log.close();

    ifstream result("build/test-hash-print.log");
    BOOST_REQUIRE(result.is_open());
    result.seekg(printStart);

    string line;
    bool found = false;
    while (getline(result, line)) {
        if (line.find("[book: one]") != string::npos) {
            found = true;
        }
    }
    BOOST_TEST(found);
}