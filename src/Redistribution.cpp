#include "../include/Redistribution.h"
#include "../include/Storage.h"
#include <algorithm>
#include <utility>

using namespace std;

static bool setChildKey(Node& parent, int childIndex, int maxKey) {
    for (int i = 0; i < parent.count(); i++) {
        if (parent.ref(i) == childIndex) {
            parent.key(i) = maxKey;
            return true;
        }
    }
    return false;
}

static bool updateAncestors(fstream& file, const vector<int>& path, int level) {
    for (int i = level; i > 0; i--) {
        Node child, parent;
        if (!readNode(file, path[i], child)) return false;
        if (!readNode(file, path[i - 1], parent)) return false;
        if (!setChildKey(parent, path[i], child.maxKey())) return false;
        if (!writeNode(file, path[i - 1], parent)) return false;
    }
    return true;
}

int redistribute(fstream& file, const vector<int>& path, int level, int key, int value) {

    if (level <= 0 || level >= static_cast<int>(path.size())) return -1;

    int nodeIndex = path[level];
    int parentIndex = path[level - 1];
    Node node, parent;
    if (!readNode(file, nodeIndex, node)) return -2;
    if (!readNode(file, parentIndex, parent)) return -2;
    if (node.count() != M) return -1;

    int pos = 0;
    while (pos < parent.count() && parent.ref(pos) != nodeIndex) pos++;
    if (pos == parent.count()) return -1;

    int candidates[2] = { pos - 1, pos + 1 };
    for (int c = 0; c < 2; c++) {
        int siblingPos = candidates[c];
        if (siblingPos < 0 || siblingPos >= parent.count()) continue;

        int siblingIndex = parent.ref(siblingPos);
        Node sibling;
        if (!readNode(file, siblingIndex, sibling)) return -2;
        if (sibling.flag() != node.flag()) continue;   
        if (sibling.count() >= M) continue;            

        vector<pair<int, int>> entries;
        for (int i = 0; i < node.count(); i++)
            entries.push_back({ node.key(i), node.ref(i) });
        for (int i = 0; i < sibling.count(); i++)
            entries.push_back({ sibling.key(i), sibling.ref(i) });
        for (const auto& e : entries)
            if (e.first == key) return -1;   
        entries.push_back({ key, value });
        sort(entries.begin(), entries.end());

        bool siblingIsLeft = siblingPos < pos;
        int leftIndex = siblingIsLeft ? siblingIndex : nodeIndex;
        int rightIndex = siblingIsLeft ? nodeIndex : siblingIndex;

        int total = static_cast<int>(entries.size());
        int leftCount = siblingIsLeft ? total / 2 : total - total / 2;

        Node left, right;
        left.flag() = node.flag();
        right.flag() = node.flag();
        int receiver = -1;

        for (int i = 0; i < total; i++) {
            bool goesLeft = i < leftCount;
            Node& target = goesLeft ? left : right;
            int slot = goesLeft ? i : i - leftCount;
            target.key(slot) = entries[i].first;
            target.ref(slot) = entries[i].second;
            if (entries[i].first == key)
                receiver = goesLeft ? leftIndex : rightIndex;
        }

        if (!setChildKey(parent, leftIndex, left.maxKey())) return -1;
        if (!setChildKey(parent, rightIndex, right.maxKey())) return -1;

        if (!writeNode(file, leftIndex, left)) return -2;
        if (!writeNode(file, rightIndex, right)) return -2;
        if (!writeNode(file, parentIndex, parent)) return -2;
        if (!updateAncestors(file, path, level - 1)) return -2;

        return receiver;
    }
    return -1;
}