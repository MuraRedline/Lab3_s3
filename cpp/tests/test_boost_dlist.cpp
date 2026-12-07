#include <boost/test/unit_test.hpp>
#include "dlist.h"
#include <sstream>

BOOST_AUTO_TEST_CASE(dlist_insert_and_delete) {
    DoubleList list;
    ofstream log("build/test-dlist.log");
    BOOST_REQUIRE(log.is_open());

    list.dlistInsertHead("b", log, "DPUSH");
    list.dlistInsertTail("d", log, "DAPPEND");
    list.dlistInsertBefore("b", "a", log);
    list.dlistInsertAfter("b", "c", log);
    list.dlistPrint(log, "PRINT"); // a b c d

    list.dlistDeleteBefore("b", log); // Удаляем a.
    list.dlistDeleteAfter("b", log);  // Удаляем c.
    list.dlistPrint(log, "PRINT");   // b d

    // Нет нужного соседа или самого элемента. Список должен остаться прежним.
    list.dlistDeleteBefore("b", log);
    list.dlistDeleteAfter("d", log);
    list.dlistInsertBefore("missing", "x", log);
    list.dlistInsertAfter("missing", "x", log);
    list.dlistPrint(log, "PRINT");   // b d

    list.dlistInsertTail("e", log, "DAPPEND");
    list.dlistDelete("d", log);
    list.dlistPrint(log, "PRINT");   // b e

    list.dlistDeleteHead(log);
    list.dlistDeleteEnd(log);
    list.dlistPrint(log, "PRINT");   // Список пуст.

    log.close();

    ifstream result("build/test-dlist.log");
    BOOST_REQUIRE(result.is_open());

    ostringstream actual;
    actual << result.rdbuf();

    const string expected =
        "a b c d \n"
        "b d \n"
        "b d \n"
        "b e \n"
        "PRINT: empty\n";

    BOOST_TEST(actual.str() == expected);
}

BOOST_AUTO_TEST_CASE(dlist_find_existing_and_missing) {
    DoubleList list;
    ofstream log("/dev/null");

    list.dlistInsertHead("a", log, "DPUSH");
    list.dlistInsertTail("b", log, "DAPPEND");

    ostringstream output;
    streambuf* oldBuffer = cout.rdbuf(output.rdbuf());
    list.dlistGet("b", log);
    list.dlistGet("missing", log);
    cout.rdbuf(oldBuffer);

    const string expected =
        "Число 'b' найдено в двусвязном списке.\n"
        "Число 'missing' не найдено в двусвязном списке.\n";

    BOOST_TEST(output.str() == expected);
}

BOOST_AUTO_TEST_CASE(dlist_endpoints) {
    DoubleList list;
    ofstream log("build/boost-dlist-ends.log");
    BOOST_REQUIRE(log.is_open());

    list.dlistDeleteHead(log);
    list.dlistDeleteEnd(log);
    list.dlistPrint(log, "PRINT");

    list.dlistInsertTail("b", log, "DAPPEND");
    list.dlistInsertHead("a", log, "DPUSH");
    list.dlistInsertAfter("b", "d", log);
    list.dlistInsertBefore("d", "c", log);
    list.dlistPrint(log, "PRINT");

    list.dlistDeleteBefore("d", log);
    list.dlistDeleteAfter("b", log);
    list.dlistPrint(log, "PRINT");
    list.dlistDeleteEnd(log);
    list.dlistDeleteHead(log);
    list.dlistPrint(log, "PRINT");

    log.close();
    ifstream result("build/boost-dlist-ends.log");
    ostringstream actual;
    actual << result.rdbuf();
    const string expected = "PRINT: empty\na b c d \na b \nPRINT: empty\n";
    BOOST_TEST(actual.str() == expected);
}
