#pragma once

#include <iostream>
#include <string>
#include <fstream>
using namespace std;

class Tree {
private:
    friend class Snapshot;
    // Узел бинарного дерева
    struct TreeNode {
        int value;
        TreeNode* left;
        TreeNode* right;

        TreeNode(int val) : value(val), left(nullptr), right(nullptr) {}
    };

    TreeNode* root = nullptr;

    void addTree(TreeNode*& root, int value, ofstream& outFile);
    void printTree(TreeNode* root, int level);
    int countNumNodes(TreeNode* root);
    bool checkComplete(TreeNode* root, int index, int numberNodes, ofstream& outFile);
    void isCompleteBinaryTree(TreeNode* root, ofstream& outFile);
    bool searchTree(TreeNode* root, int value, ofstream& outFile);
    void deleteNameTree(TreeNode* tree);

public:
    Tree() = default;
    ~Tree();
    Tree(const Tree&) = delete;
    Tree& operator=(const Tree&) = delete;

    // Функции для работы с деревом
    void addTree(int value, ofstream& outFile);
    void printTree(int level);
    int countNumNodes();
    bool checkComplete(int index, int numberNodes, ofstream& outFile);
    void isCompleteBinaryTree(ofstream& outFile);
    bool searchTree(int value, ofstream& outFile);
};
