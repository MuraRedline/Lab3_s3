#include "snapshot.h"
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <unistd.h>

namespace {
const uint32_t maxString = 1024 * 1024;
const uint32_t maxNodes = 100000;
const int maxTreeDepth = 1024;
const char signature[] = "LR3B1";

bool writeNumber(ostream& file, uint32_t number) {
    for (int i = 0; i < 4; i++) {
        file.put(static_cast<char>(number & 255));
        number >>= 8;
    }
    return bool(file);
}

bool readNumber(istream& file, uint32_t& number) {
    number = 0;
    for (int i = 0; i < 4; i++) {
        int byte = file.get();
        if (byte == EOF) return false;
        number |= uint32_t(byte) << (i * 8);
    }
    return true;
}

bool writeString(ostream& file, const string& value) {
    return value.size() <= maxString && writeNumber(file, uint32_t(value.size())) &&
           bool(file.write(value.data(), value.size()));
}

bool readString(istream& file, string& value) {
    uint32_t size;
    if (!readNumber(file, size) || size > maxString) return false;
    value.resize(size);
    return bool(file.read(value.data(), size));
}

template<class NodeType>
bool writeList(ostream& file, const NodeType* head) {
    uint32_t count = 0;
    for (auto node = head; node; node = node->next) {
        if (++count > maxNodes) return false;
    }
    if (!writeNumber(file, count)) return false;
    for (auto node = head; node; node = node->next) {
        if (!writeString(file, node->value)) return false;
    }
    return true;
}

template<class NodeType>
bool readList(istream& file, NodeType*& head, NodeType*& tail) {
    uint32_t count;
    if (!readNumber(file, count) || count > maxNodes) return false;
    for (uint32_t i = 0; i < count; i++) {
        string value;
        if (!readString(file, value)) return false;
        auto node = new NodeType{};
        node->value.swap(value);
        if (tail) tail->next = node;
        else head = node;
        tail = node;
    }
    return true;
}
}

bool Snapshot::writeTree(ostream& file, const Tree::TreeNode* node, int depth) {
    if (!node) return bool(file.put(0));
    if (depth >= maxTreeDepth) return false;
    return bool(file.put(1)) && writeNumber(file, uint32_t(node->value)) &&
           writeTree(file, node->left, depth + 1) && writeTree(file, node->right, depth + 1);
}

bool Snapshot::readTree(istream& file, Tree::TreeNode*& node, int depth) {
    int tag = file.get();
    if (tag == 0) return true;
    uint32_t value;
    if (tag != 1 || depth >= maxTreeDepth || !readNumber(file, value)) return false;
    int64_t signedValue = value;
    if (value > INT32_MAX) signedValue -= INT64_C(4294967296);
    node = new Tree::TreeNode(int(signedValue));
    return readTree(file, node->left, depth + 1) && readTree(file, node->right, depth + 1);
}

bool Snapshot::writeData(ostream& file, const DataName& data) {
    if (data.type == 'S') return writeList(file, data.stack.top);
    if (data.type == 'Q') return writeList(file, data.queue.front);
    if (data.type == 'L') return writeList(file, data.list.head);
    if (data.type == 'D') return writeList(file, data.doubleList.head);
    if (data.type == 'T') return writeTree(file, data.tree.root, 0);
    if (data.type == 'A') {
        if (!writeNumber(file, data.array->size)) return false;
        for (int i = 0; i < data.array->size; i++) {
            if (!writeString(file, data.array->data[i])) return false;
        }
        return true;
    }
    if (data.type == 'H') {
        if (!writeNumber(file, data.hash->elementCount)) return false;
        for (int i = 0; i < data.hash->elementCount; i++) {
            if (!writeString(file, data.hash->elements[i].key) ||
                !writeString(file, data.hash->elements[i].value)) return false;
        }
        return true;
    }
    return false;
}

bool Snapshot::readData(istream& file, DataName& data) {
    if (data.type == 'S') {
        Stack::StackNode* tail = nullptr;
        return readList(file, data.stack.top, tail);
    }
    if (data.type == 'Q') return readList(file, data.queue.front, data.queue.rear);
    if (data.type == 'L') {
        List::ListNode* tail = nullptr;
        return readList(file, data.list.head, tail);
    }
    if (data.type == 'D') {
        if (!readList(file, data.doubleList.head, data.doubleList.tail)) return false;
        DoubleList::DoubleListNode* previous = nullptr;
        for (auto node = data.doubleList.head; node; node = node->next) {
            node->prev = previous;
            previous = node;
        }
        return true;
    }
    if (data.type == 'T') return readTree(file, data.tree.root, 0);
    uint32_t count;
    if (!readNumber(file, count)) return false;
    if (data.type == 'A') {
        if (count > uint32_t(data.array->capacity)) return false;
        for (uint32_t i = 0; i < count; i++) {
            if (!readString(file, data.array->data[i])) return false;
        }
        data.array->size = int(count);
        return true;
    }
    if (data.type == 'H') {
        if (count > uint32_t(data.hash->size)) return false;
        for (uint32_t i = 0; i < count; i++) {
            auto& item = data.hash->elements[i];
            if (!readString(file, item.key) || item.key.empty() || !readString(file, item.value)) return false;
            int slot = data.hash->findSlot(item.key, true);
            if (slot < 0 || data.hash->buckets[slot] != -1) return false;
            data.hash->buckets[slot] = int(i);
        }
        data.hash->elementCount = int(count);
        return true;
    }
    return false;
}

bool Snapshot::save(const string& path, const DataName* data) {
    string temporary = path + ".XXXXXX";
    int descriptor = mkstemp(temporary.data());
    if (descriptor == -1) return false;
    close(descriptor);
    ofstream file(temporary, ios::binary);
    if (!file) {
        remove(temporary.c_str());
        return false;
    }
    file.write(signature, sizeof(signature) - 1);
    uint32_t count = 0;
    for (auto current = data; current; current = current->next) {
        if (++count > maxNodes || !file.put(current->type) ||
            !writeString(file, current->name) || !writeData(file, *current)) {
            file.setstate(ios::failbit);
            break;
        }
    }
    file.put(0);
    file.close();
    if (file && rename(temporary.c_str(), path.c_str()) == 0) return true;
    remove(temporary.c_str());
    return false;
}

bool Snapshot::load(const string& path, DataName*& data) {
    ifstream file(path, ios::binary);
    char header[sizeof(signature) - 1];
    if (!file.read(header, sizeof(header)) || string(header, sizeof(header)) != signature) return false;

    DataName* loaded = nullptr;
    DataName* ordered = nullptr;
    uint32_t count = 0;
    int type = file.get();
    while (type != 0) {
        string name;
        if (type == EOF || string("SQLDTAH").find(char(type)) == string::npos ||
            ++count > maxNodes || !readString(file, name) || name.empty() ||
            findData(loaded, char(type), name)) break;
        if (!readData(file, *addData(loaded, char(type), name))) break;
        type = file.get();
    }
    if (type != 0 || file.peek() != EOF) {
        deleteData(loaded);
        return false;
    }
    while (loaded) {
        DataName* current = loaded;
        loaded = current->next;
        current->next = ordered;
        ordered = current;
    }
    deleteData(data);
    data = ordered;
    return true;
}
