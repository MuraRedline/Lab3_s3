#include <gtest/gtest.h>
#include "hashtable.h"

TEST(HashTableTest, HashAddUpdateDelete){
    HashTable Table(10);
    ofstream log("build/test-hash.log");

    ASSERT_TRUE(log.is_open());

    Table.HSET("book", "one", log);
    EXPECT_EQ(Table.HGET("book", log), "one");

    Table.HSET("book", "two", log);
    EXPECT_EQ(Table.HGET("book", log), "two");

    Table.HDEL("book", log);
    EXPECT_TRUE(Table.HGET("book", log).empty());
}

TEST(HashTableTest, HashCollision) {
    HashTable table(10);
    ofstream log("/dev/null");

    // У ключей "a" и "k" одинаковый начальный индекс при размере 10.
    table.HSET("a", "first", log);
    table.HSET("k", "second", log);

    EXPECT_EQ(table.HGET("a", log), "first");
    EXPECT_EQ(table.HGET("k", log), "second");

    // Удаление одного ключа не должно мешать поиску другого.
    table.HDEL("a", log);
    EXPECT_EQ(table.HGET("k", log), "second");
}
TEST(HashTableTest, HashPrint) {
    HashTable table(10);
    ofstream log("build/test-hash-print.log");
    ASSERT_TRUE(log.is_open());

    table.HSET("book", "one", log);

    // Запоминаем, где в журнале начинается вывод PRINT.
    const auto printStart = log.tellp();
    table.PRINT(log);
    log.close();

    ifstream result("build/test-hash-print.log");
    ASSERT_TRUE(result.is_open());
    result.seekg(printStart);

    string line;
    bool found = false;
    while (getline(result, line)) {
        if (line.find("[book: one]") != string::npos) {
            found = true;
        }
    }
    EXPECT_TRUE(found);
}