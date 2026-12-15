#ifndef INSERTION_H
#define INSERTION_H

#include "IndexNode.h"

bool insertIntoLeaf(IndexNode& node, int key, int byteOffset);

bool splitLeaf(
    const IndexNode& oldNode,
    int key,
    int byteOffset,
    IndexNode& leftNode,
    IndexNode& rightNode,
    int& leftMaxKey,
    int& rightMaxKey
);

#endif