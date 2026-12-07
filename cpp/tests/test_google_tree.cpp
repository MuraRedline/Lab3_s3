#include <gtest/gtest.h>
#include "tree.h"
#include <sstream>

TEST(TreeTest, TreeAddAndSearch) {
    Tree tree;
    ofstream log("/dev/null");

    // В пустом дереве ничего нет.
    EXPECT_FALSE(tree.searchTree(10, log));

    tree.addTree(10, log);
    tree.addTree(5, log);
    tree.addTree(15, log);

    EXPECT_EQ(tree.countNumNodes(), 3);
    EXPECT_TRUE(tree.searchTree(10, log));  // Корень.
    EXPECT_TRUE(tree.searchTree(5, log));   // Левый узел.
    EXPECT_TRUE(tree.searchTree(15, log));  // Правый узел.
    EXPECT_FALSE(tree.searchTree(99, log)); // Такого значения нет.
}

TEST(TreeTest, TreeCheckComplete) {
    Tree tree;
    ofstream log("/dev/null");

    tree.addTree(10, log);
    tree.addTree(15, log);

    // У корня есть правый ребёнок, а левое место пустое.
    EXPECT_FALSE(tree.checkComplete(0, tree.countNumNodes(), log));

    tree.addTree(5, log);

    // Теперь у корня есть оба ребёнка.
    EXPECT_TRUE(tree.checkComplete(0, tree.countNumNodes(), log));
}

TEST(TreeTest, TreePrint) {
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
    EXPECT_EQ(output.str(), "   15\n10\n   5\n");
}

TEST(TreeTest, CompleteResult) {
    Tree tree;
    ofstream operations("/dev/null");
    tree.addTree(10, operations);
    tree.addTree(15, operations);

    // У корня есть только правый потомок.
    ofstream log("build/google-tree-complete.log");
    ASSERT_TRUE(log.is_open());
    tree.isCompleteBinaryTree(log);
    log.close();
    ifstream incomplete("build/google-tree-complete.log");
    string line;
    ASSERT_TRUE(static_cast<bool>(getline(incomplete, line)));
    EXPECT_TRUE(line == "COMPLETE: no");
    incomplete.close();

    // Добавляем левого потомка и заново проверяем результат.
    tree.addTree(5, operations);
    log.open("build/google-tree-complete.log");
    ASSERT_TRUE(log.is_open());
    tree.isCompleteBinaryTree(log);
    log.close();
    ifstream complete("build/google-tree-complete.log");
    ASSERT_TRUE(static_cast<bool>(getline(complete, line)));
    EXPECT_TRUE(line == "COMPLETE: yes");
}
