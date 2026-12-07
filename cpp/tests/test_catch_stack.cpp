#include <catch2/catch_test_macros.hpp>
#include "stack.h"
#include <sstream>

TEST_CASE("Stack.StackPushAndPop") {
    Stack stack;
    ofstream log("build/test-stack.log");
    REQUIRE(log.is_open());

    stack.push("first", log);
    stack.push("second", log);
    stack.pop(log);
    stack.pop(log);
    stack.pop(log); // Стек уже пуст.
    log.close();

    ifstream result("build/test-stack.log");
    REQUIRE(result.is_open());

    ostringstream actual;
    actual << result.rdbuf();

    const string expected =
        "SPUSH first\n"
        "SPUSH second\n"
        "SPOP: Removed 'second'\n"
        "SPOP: Removed 'first'\n"
        "SPOP: Error - Stack is empty!\n";

    CHECK(actual.str() == expected);
}

TEST_CASE("Stack.StackPrint") {
    Stack stack;
    ofstream log("build/test-stack-print.log");
    REQUIRE(log.is_open());

    stack.printStack(log); // Печать пустого стека.

    stack.push("first", log);
    stack.push("second", log);
    stack.printStack(log); // Печать от вершины к низу.

    log.close();

    ifstream result("build/test-stack-print.log");
    REQUIRE(result.is_open());

    ostringstream actual;
    actual << result.rdbuf();

    const string expected =
        "PRINT: Stack is empty!\n"
        "SPUSH first\n"
        "SPUSH second\n"
        "PRINT: second first \n";

    CHECK(actual.str() == expected);
}