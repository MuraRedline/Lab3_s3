#include <boost/test/unit_test.hpp>
#include "tree.h"
#include <sstream>

BOOST_AUTO_TEST_CASE(tree_add_and_search) {
    Tree tree;
    ofstream log("/dev/null");

    // В пустом дереве ничего нет.
    BOOST_TEST(!tree.searchTree(10, log));

    tree.addTree(10, log);
    tree.addTree(5, log);
    tree.addTree(15, log);

    BOOST_TEST(tree.countNumNodes() == 3);
    BOOST_TEST(tree.searchTree(10, log));  // Корень.
    BOOST_TEST(tree.searchTree(5, log));   // Левый узел.
    BOOST_TEST(tree.searchTree(15, log));  // Правый узел.
    BOOST_TEST(!tree.searchTree(99, log)); // Такого значения нет.
}

BOOST_AUTO_TEST_CASE(tree_check_complete) {
    Tree tree;
    ofstream log("/dev/null");

    tree.addTree(10, log);
    tree.addTree(15, log);

    // У корня есть правый ребёнок, а левое место пустое.
    BOOST_TEST(!tree.checkComplete(0, tree.countNumNodes(), log));

    tree.addTree(5, log);

    // Теперь у корня есть оба ребёнка.
    BOOST_TEST(tree.checkComplete(0, tree.countNumNodes(), log));
}

BOOST_AUTO_TEST_CASE(tree_print) {
    Tree tree;
    ofstream log("/dev/null");

    tree.addTree(10, log);
    tree.addTree(5, log);
    tree.addTree(15, log);

    // Временно записываем вывод cout в строку, чтобы сравнить его.
    ostringstream output;
    streambuf* oldBuffer = cout.rdbuf(output.rdbuf());
    tree.printTree(0);
    cout.rdbuf(oldBuffer);

    // Твой printTree сначала печатает правую ветвь, затем корень и левую.
    BOOST_TEST(output.str() == "   15\n10\n   5\n");
}

BOOST_AUTO_TEST_CASE(tree_complete_result) {
    Tree tree;
    ofstream operations("/dev/null");
    tree.addTree(10, operations);
    tree.addTree(15, operations);

    // У корня есть только правый потомок.
    ofstream log("build/boost-tree-complete.log");
    BOOST_REQUIRE(log.is_open());
    tree.isCompleteBinaryTree(log);
    log.close();
    ifstream incomplete("build/boost-tree-complete.log");
    string line;
    BOOST_REQUIRE(static_cast<bool>(getline(incomplete, line)));
    BOOST_TEST(line == "COMPLETE: no");
    incomplete.close();

    // Добавляем левого потомка и заново проверяем результат.
    tree.addTree(5, operations);
    log.open("build/boost-tree-complete.log");
    BOOST_REQUIRE(log.is_open());
    tree.isCompleteBinaryTree(log);
    log.close();
    ifstream complete("build/boost-tree-complete.log");
    BOOST_REQUIRE(static_cast<bool>(getline(complete, line)));
    BOOST_TEST(line == "COMPLETE: yes");
}
