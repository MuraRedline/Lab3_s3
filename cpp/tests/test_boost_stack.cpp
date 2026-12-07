#include <boost/test/unit_test.hpp>
#include "stack.h"
#include <sstream>

BOOST_AUTO_TEST_CASE(stack_push_and_pop) {
    Stack stack;
    ofstream log("build/test-stack.log");
    BOOST_REQUIRE(log.is_open());

    stack.push("first", log);
    stack.push("second", log);
    stack.pop(log);
    stack.pop(log);
    stack.pop(log); // Стек уже пуст.
    log.close();

    ifstream result("build/test-stack.log");
    BOOST_REQUIRE(result.is_open());

    ostringstream actual;
    actual << result.rdbuf();

    const string expected =
        "SPUSH first\n"
        "SPUSH second\n"
        "SPOP: Removed 'second'\n"
        "SPOP: Removed 'first'\n"
        "SPOP: Error - Stack is empty!\n";

    BOOST_TEST(actual.str() == expected);
}

BOOST_AUTO_TEST_CASE(stack_print) {
    Stack stack;
    ofstream log("build/test-stack-print.log");
    BOOST_REQUIRE(log.is_open());

    stack.printStack(log); // Печать пустого стека.

    stack.push("first", log);
    stack.push("second", log);
    stack.printStack(log); // Печать от вершины к низу.

    log.close();

    ifstream result("build/test-stack-print.log");
    BOOST_REQUIRE(result.is_open());

    ostringstream actual;
    actual << result.rdbuf();

    const string expected =
        "PRINT: Stack is empty!\n"
        "SPUSH first\n"
        "SPUSH second\n"
        "PRINT: second first \n";

    BOOST_TEST(actual.str() == expected);
}