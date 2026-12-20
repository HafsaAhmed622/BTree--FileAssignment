#include "../include/ParentRoot.h"
#include "../include/Storage.h"
#include <utility>
#include <vector>
using namespace std;

static vector<pair<int, int>> toEntries(const Node& node) {
    vector<pair<int, int>> entries;
    for (int i = 0; i < node.count(); i++)
        entries.push_back({ node.key(i), node.ref(i) });
    return entries;
}

static Node buildNode(int flag, const vector<pair<int, int>>& entries, int from, int to) {
    Node node;
    node.flag() = flag;
    for (int i = from; i < to; i++) {
        node.key(i - from) = entries[i].first;
        node.ref(i - from) = entries[i].second;
    }
    return node;
}

static int childSlot(const Node& parent, int childIndex) {
    for (int j = 0; j < parent.count(); j++)
        if (parent.ref(j) == childIndex) return j;
    return -1;
}

int countFreeNodes(fstream& file) {
    Node head;
    if (!readNode(file, 0, head)) return -1;
    int count = 0;
    int index = head.nextFree();
    while (index != -1) {
        Node node;
        if (!readNode(file, index, node)) return -1;
        count++;
        index = node.nextFree();
    }
    return count;
}

int nodesNeededForSplit(fstream& file, const vector<int>& path) {
    int needed = 0;
    int level = static_cast<int>(path.size()) - 1;
    while (true) {
        if (level == 0) {
            needed += 2;
            break;
        }
        needed += 1;
        Node parent;
        if (!readNode(file, path[level - 1], parent)) return -1;
        if (parent.count() < M) break;
        level--;
    }
    return needed;
}

bool refreshAncestorKeys(fstream& file, const vector<int>& path, int level) {
    for (int i = level; i > 0; i--) {
        Node child, parent;
        if (!readNode(file, path[i], child)) return false;
        if (!readNode(file, path[i - 1], parent)) return false;
        int slot = childSlot(parent, path[i]);
        if (slot < 0) return false;
        parent.key(slot) = child.maxKey();
        if (!writeNode(file, path[i - 1], parent)) return false;
    }
    return true;
}

bool insertSeparatorIntoParent(fstream& file, const vector<int>& path, int level,
                               int leftMaxKey, int rightIndex, int rightMaxKey) {
    if (level <= 0 || level >= static_cast<int>(path.size())) return false;
    int parentIndex = path[level - 1];
    int childIndex = path[level];

    Node parent;
    if (!readNode(file, parentIndex, parent)) return false;

    int pos = childSlot(parent, childIndex);
    if (pos < 0) return false;
    vector<pair<int, int>> entries = toEntries(parent);
    entries[pos].first = leftMaxKey;
    entries.insert(entries.begin() + pos + 1,
                   make_pair(rightMaxKey, rightIndex));
    int total = static_cast<int>(entries.size());

    if (total <= M) {
        Node updated = buildNode(parent.flag(), entries, 0, total);
        if (!writeNode(file, parentIndex, updated)) return false;
        return refreshAncestorKeys(file, path, level - 1);
    }

    int half = total / 2;
    Node leftPart = buildNode(parent.flag(), entries, 0, half);
    Node rightPart = buildNode(parent.flag(), entries, half, total);
    int leftMax = entries[half - 1].first;
    int rightMax = entries[total - 1].first;

    if (level - 1 == 0) {
        int newLeft, newRight;
        return makeNewRoot(file, leftPart, rightPart, leftMax, rightMax, newLeft, newRight);
    }

    int newIndex = allocateNode(file);
    if (newIndex < 0) return false;
    if (!writeNode(file, parentIndex, leftPart)) return false;
    if (!writeNode(file, newIndex, rightPart)) return false;
    return insertSeparatorIntoParent(file, path, level - 1, leftMax, newIndex, rightMax);
}

bool makeNewRoot(fstream& file, const Node& leftChild, const Node& rightChild,
                 int leftMaxKey, int rightMaxKey, int& leftIndex, int& rightIndex) {
    leftIndex = allocateNode(file);
    if (leftIndex < 0) return false;
    rightIndex = allocateNode(file);
    if (rightIndex < 0) return false;
    if (!writeNode(file, leftIndex, leftChild)) return false;
    if (!writeNode(file, rightIndex, rightChild)) return false;
    Node root;
    root.flag() = 1;
    root.key(0) = leftMaxKey;
    root.ref(0) = leftIndex;
    root.key(1) = rightMaxKey;
    root.ref(1) = rightIndex;
    return writeNode(file, ROOT, root);
}