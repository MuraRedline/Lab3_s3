#include <catch2/catch_test_macros.hpp>
#include "hashtable.h"

TEST_CASE("HashTable.HashAddUpdateDelete"){
    HashTable Table(10);
    ofstream log("build/test-hash.log");

    REQUIRE(log.is_open());

    Table.HSET("book", "one", log);
    CHECK(Table.HGET("book", log) == "one");

    Table.HSET("book", "two", log);
    CHECK(Table.HGET("book", log) == "two");

    Table.HDEL("book", log);
    CHECK(Table.HGET("book", log).empty());
}

TEST_CASE("HashTable.HashCollision") {
    HashTable table(10);
    ofstream log("/dev/null");

    // У ключей "a" и "k" одинаковый начальный индекс при размере 10.
    table.HSET("a", "first", log);
    table.HSET("k", "second", log);

    CHECK(table.HGET("a", log) == "first");
    CHECK(table.HGET("k", log) == "second");

    // Удаление одного ключа не должно мешать поиску другого.
    table.HDEL("a", log);
    CHECK(table.HGET("k", log) == "second");
}
TEST_CASE("HashTable.HashPrint") {
    HashTable table(10);
    ofstream log("build/test-hash-print.log");
    REQUIRE(log.is_open());

    table.HSET("book", "one", log);

    // Запоминаем, где в журнале начинается вывод PRINT.
    const auto printStart = log.tellp();
    table.PRINT(log);
    log.close();

    ifstream result("build/test-hash-print.log");
    REQUIRE(result.is_open());
    result.seekg(printStart);

    string line;
    bool found = false;
    while (getline(result, line)) {
        if (line.find("[book: one]") != string::npos) {
            found = true;
        }
    }
    CHECK(found);
}