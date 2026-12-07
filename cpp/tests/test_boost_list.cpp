#include <boost/test/unit_test.hpp>
#include "list.h"
#include <sstream>

BOOST_AUTO_TEST_CASE(list_insert_and_delete) {
    List list;
    ofstream log("build/test-list.log");
    BOOST_REQUIRE(log.is_open());

    list.listInsertHead("b", log, "LPUSH");
    list.listInsertBefore("b", "a", log);
    list.listInsertAfter("b", "c", log);
    list.listInsertTail("d", log, "LAPPEND");
    list.listPrint(log, "PRINT"); // a b c d

    list.listDeleteBefore("b", log); // Удаляем a.
    list.listDeleteAfter("b", log);  // Удаляем c.
    list.listPrint(log, "PRINT");   // b d

    // Элемента нет. Обе операции должны оставить список как есть.
    list.listInsertAfter("missing", "x", log);
    list.listDeleteBefore("missing", log);
    list.listPrint(log, "PRINT");   // b d

    list.listInsertTail("e", log, "LAPPEND");
    list.listDelete("d", log);      // Удаляем по значению.
    list.listPrint(log, "PRINT");   // b e

    list.listDeleteHead(log);
    list.listDeleteEnd(log);
    list.listPrint(log, "PRINT");   // Список пуст.

    log.close();

    ifstream result("build/test-list.log");
    BOOST_REQUIRE(result.is_open());

    ostringstream actual;
    actual << result.rdbuf();

    const string expected =
        "LPUSH b\n"
        "PRINT: a b c d \n"
        "PRINT: b d \n"
        "PRINT: b d \n"
        "PRINT: b e \n";

    BOOST_TEST(actual.str() == expected);
}

BOOST_AUTO_TEST_CASE(list_empty_operations) {
    List list;
    ofstream log("/dev/null");
    ostringstream output;
    streambuf* previous = cout.rdbuf(output.rdbuf());
    list.listInsertBefore("x", "a", log);
    list.listInsertAfter("x", "a", log);
    list.listDeleteBefore("x", log);
    list.listDeleteAfter("x", log);
    list.listDelete("x", log);
    list.listDeleteHead(log);
    list.listDeleteEnd(log);
    list.listGet("x", log);
    list.listPrint(log, "PRINT");
    cout.rdbuf(previous);

    const string expected =
        "Список пуст!\nСписок пуст!\nСписок пуст!\nСписок пуст!\n"
        "Список пуст! Нечего удалять.\nСписок пуст! Нечего удалять.\n"
        "Список пуст! Нечего удалять.\nЧисло 'x' не найдено.\nСписок пуст!\n";
    BOOST_TEST(output.str() == expected);
}

BOOST_AUTO_TEST_CASE(list_search_and_edges) {
    List list;
    ofstream log("build/test-list-edges.log");
    list.listInsertTail("a", log, "LAPPEND");
    list.listInsertTail("c", log, "LAPPEND");
    list.listInsertBefore("c", "b", log);
    list.listInsertTail("d", log, "LAPPEND");

    ostringstream output;
    streambuf* previous = cout.rdbuf(output.rdbuf());
    list.listGet("c", log);
    list.listGet("x", log);
    list.listDeleteBefore("a", log);
    list.listDeleteAfter("d", log);
    list.listDeleteBefore("x", log);
    list.listDeleteAfter("x", log);
    list.listDelete("x", log);
    cout.rdbuf(previous);

    const string expected =
        "Число 'c' найдено.\nЧисло 'x' не найдено.\n"
        "Перед элементом 'a' нет узла.\nПосле элемента 'd' нет узла.\n"
        "Элемент 'x' не найден.\nЭлемент 'x' не найден.\nЭлемент 'x' не найден.\n";
    BOOST_TEST(output.str() == expected);

    list.listPrint(log, "PRINT");       // a b c d
    list.listDeleteEnd(log);            // Удаляем d.
    list.listDeleteBefore("c", log);    // Удаляем b из середины.
    list.listDelete("a", log);          // Удаляем голову по значению.
    list.listPrint(log, "PRINT");       // Остался c, его освободит деструктор.
    log.close();

    ifstream result("build/test-list-edges.log");
    ostringstream actual;
    actual << result.rdbuf();
    BOOST_TEST(actual.str() == "PRINT: a b c d \nPRINT: c \n");
}
