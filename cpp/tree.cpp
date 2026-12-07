#include "tree.h"

// Добавление элемента в дерево
void Tree::addTree(TreeNode*& root, int value, ofstream& outFile) {
    if (!root) {
        root = new TreeNode(value);
        outFile << "ADD " << value << endl;
        cout << "Элемент '" << value << "' добавлен как корень дерева." << endl;
        return;
    }

    if (value <= root->value) {
        addTree(root->left, value, outFile);
    } else {
        addTree(root->right, value, outFile);
    }
}

// Печать дерева
void Tree::printTree(TreeNode* root, int level) {
    if (root != nullptr) {
        printTree(root->right, level + 1);
        for (int i = 0; i < level; ++i) {
            cout << "   ";
        }
        cout << root->value << endl;
        printTree(root->left, level + 1);
    }
}

// Подсчёт количества узлов в дереве
int Tree::countNumNodes(TreeNode* root) {
    if (root == nullptr) {
        return 0;
    }
    return 1 + countNumNodes(root->left) + countNumNodes(root->right);
}

// Проверка на полное дерево
bool Tree::checkComplete(TreeNode* root, int index, int numberNodes, ofstream& outFile) {
    if (!root) {
        return true;
    }

    if (index >= numberNodes) {
        outFile << "COMPLETE: no" << endl;
        cout << "Дерево не является полным." << endl;
        return false;
    }

    return checkComplete(root->left, 2 * index + 1, numberNodes, outFile) &&
           checkComplete(root->right, 2 * index + 2, numberNodes, outFile);
}

// Проверка на полноту бинарного дерева (главная функция)
void Tree::isCompleteBinaryTree(TreeNode* root, ofstream& outFile) {
    int nodeCount = countNumNodes(root); // Считаем количество узлов
    int index = 0; // Начинаем с индекса 0

    if (checkComplete(root, index, nodeCount, outFile)) {
        outFile << "COMPLETE: yes" << endl;
        cout << "Дерево является полным." << endl;
    } else {
        outFile << "COMPLETE: no" << endl;
        cout << "Дерево не является полным." << endl;
    }
}

// Поиск элемента
bool Tree::searchTree(TreeNode* root, int value, ofstream& outFile) {
    if (!root) return false;

    if (root->value == value) {
        outFile << "SEARCH " << value << ": found" << endl;
        cout << "Элемент '" << value << "' найден в дереве." << endl;
        return true;
    }

    return searchTree(root->left, value, outFile) || searchTree(root->right, value, outFile);
}

// Освобождение дерева
void Tree::deleteNameTree(TreeNode* tree) {
    if (!tree) return;
    deleteNameTree(tree->left);
    deleteNameTree(tree->right);
    delete tree;
}

Tree::~Tree() {
    deleteNameTree(root);
}

void Tree::addTree(int value, ofstream& outFile) {
    addTree(root, value, outFile);
}

void Tree::printTree(int level) {
    printTree(root, level);
}

int Tree::countNumNodes() {
    return countNumNodes(root);
}

bool Tree::checkComplete(int index, int numberNodes, ofstream& outFile) {
    return checkComplete(root, index, numberNodes, outFile);
}

void Tree::isCompleteBinaryTree(ofstream& outFile) {
    isCompleteBinaryTree(root, outFile);
}

bool Tree::searchTree(int value, ofstream& outFile) {
    return searchTree(root, value, outFile);
}
