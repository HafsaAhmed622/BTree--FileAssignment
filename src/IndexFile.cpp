#include "../include/IndexFile.h"
#include "../include/Storage.h"
#include "../include/Insertion.h"
#include "../include/Redistribution.h"
#include "../include/ParentRoot.h"
#include <iostream>

using namespace std;

void CreateIndexFileFile(const string& filename, int numberOfRecords) {
    fstream file(filename, ios::out | ios::binary | ios::trunc);
    if (!file) {
        cout << "Error opening file " << filename << endl;
        return;
    }
    for (int i = 0; i < numberOfRecords; i++) {
        Node node;
        if (i < numberOfRecords - 1)
            node.nextFree() = i + 1;
        else
            node.nextFree() = -1;

        writeNode(file, i, node);
    }
    file.close();
}

void DisplayIndexFileContent(const string &filename) {
    fstream file(filename, ios::binary | ios::in);
    if (!file) {
        cout << "Error opening file " << filename << endl;
        return;
    }
    Node node;
    for (int i = 0; readNode(file ,i ,node); i++) {
        for (int j = 0; j < NODE_INTS; j++) {
            cout << node.d[j] << " ";
        }
            cout<<endl;
    }
}

int InsertNewRecordAtIndex(const string& filename, int Key, int ByteOffset) {
    if (Key == -1 || ByteOffset < 0) return -1;
    fstream file(filename, ios::in | ios::out | ios::binary);
    if (!file) return -1;

    Node root;
    if (!readNode(file, ROOT, root)) return -1;
    if (root.flag() == -1) {
        if (allocateNode(file) != ROOT) return -1;
        Node emptyLeaf;
        emptyLeaf.flag() = 0;
        if (!writeNode(file, ROOT, emptyLeaf)) return -1;
    }

    vector<int> path;
    if (!findLeaf(file, Key, path)) return -1;
    int leafLevel = static_cast<int>(path.size()) - 1;
    int leafIndex = path[leafLevel];
    Node leaf;
    if (!readNode(file, leafIndex, leaf)) return -1;

    for (int i = 0; i < leaf.count(); i++)
        if (leaf.key(i) == Key) return -1;

    if (leaf.count() < M) {
        if (!insertIntoLeaf(leaf, Key, ByteOffset)) return -1;
        if (!writeNode(file, leafIndex, leaf)) return -1;
        if (!refreshAncestorKeys(file, path, leafLevel)) return -1;
        return leafIndex;
    }

    int rc = redistribute(file, path, leafLevel, Key, ByteOffset);
    if (rc > 0) return rc;
    if (rc == -2) return -1;

    int needed = nodesNeededForSplit(file, path);
    if (needed < 0) return -1;
    if (countFreeNodes(file) < needed) return -1;

    Node leftHalf, rightHalf;
    int leftMax, rightMax;
    if (!splitLeaf(leaf, Key, ByteOffset, leftHalf, rightHalf, leftMax, rightMax)) return -1;
    if (leafLevel == 0) {
        int rootLeft, rootRight;
        if (!makeNewRoot(file, leftHalf, rightHalf, leftMax, rightMax, rootLeft, rootRight)) return -1;
        return (Key <= leftMax) ? rootLeft : rootRight;
    }

    int newRight = allocateNode(file);
    if (newRight < 0) return -1;
    if (!writeNode(file, leafIndex, leftHalf)) return -1;
    if (!writeNode(file, newRight, rightHalf)) return -1;
    if (!insertSeparatorIntoParent(file, path, leafLevel, leftMax, newRight, rightMax)) return -1;
    return (Key <= leftMax) ? leafIndex : newRight;
}