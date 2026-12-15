#pragma once
#include "IndexNode.h"

bool insertIntoLeaf(Node& node, int key, int byteOffset);

bool splitLeaf(
    const Node& oldNode,
    int key,
    int byteOffset,
    Node& leftNode,
    Node& rightNode,
    int& leftMaxKey,
    int& rightMaxKey
);