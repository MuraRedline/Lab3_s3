#include <catch2/catch_test_macros.hpp>
#include "tree.h"
#include <sstream>

TEST_CASE("Tree.TreeAddAndSearch") {
    Tree tree;
    ofstream log("/dev/null");

    // В пустом дереве ничего нет.
    CHECK_FALSE(tree.searchTree(10, log));

    tree.addTree(10, log);
    tree.addTree(5, log);
    tree.addTree(15, log);

    CHECK(tree.countNumNodes() == 3);
    CHECK(tree.searchTree(10, log));  // Корень.
    CHECK(tree.searchTree(5, log));   // Левый узел.
    CHECK(tree.searchTree(15, log));  // Правый узел.
    CHECK_FALSE(tree.searchTree(99, log)); // Такого значения нет.
}

TEST_CASE("Tree.TreeCheckComplete") {
    Tree tree;
    ofstream log("/dev/null");

    tree.addTree(10, log);
    tree.addTree(15, log);

    // У корня есть правый ребёнок, а левое место пустое.
    CHECK_FALSE(tree.checkComplete(0, tree.countNumNodes(), log));

    tree.addTree(5, log);

    // Теперь у корня есть оба ребёнка.
    CHECK(tree.checkComplete(0, tree.countNumNodes(), log));
}

TEST_CASE("Tree.TreePrint") {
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
    CHECK(output.str() == "   15\n10\n   5\n");
}

TEST_CASE("Tree.CompleteResult") {
    Tree tree;
    ofstream operations("/dev/null");
    tree.addTree(10, operations);
    tree.addTree(15, operations);

    // У корня есть только правый потомок.
    ofstream log("build/catch-tree-complete.log");
    REQUIRE(log.is_open());
    tree.isCompleteBinaryTree(log);
    log.close();
    ifstream incomplete("build/catch-tree-complete.log");
    string line;
    REQUIRE(static_cast<bool>(getline(incomplete, line)));
    CHECK(line == "COMPLETE: no");
    incomplete.close();

    // Добавляем левого потомка и заново проверяем результат.
    tree.addTree(5, operations);
    log.open("build/catch-tree-complete.log");
    REQUIRE(log.is_open());
    tree.isCompleteBinaryTree(log);
    log.close();
    ifstream complete("build/catch-tree-complete.log");
    REQUIRE(static_cast<bool>(getline(complete, line)));
    CHECK(line == "COMPLETE: yes");
}
