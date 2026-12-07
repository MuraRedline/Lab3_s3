#pragma once

#include "DataName.h"

class Snapshot {
public:
    static bool save(const string& path, const DataName* data);
    static bool load(const string& path, DataName*& data);

private:
    static bool writeData(ostream& file, const DataName& data);
    static bool readData(istream& file, DataName& data);
    static bool writeTree(ostream& file, const Tree::TreeNode* node, int depth);
    static bool readTree(istream& file, Tree::TreeNode*& node, int depth);
};
