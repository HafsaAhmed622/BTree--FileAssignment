#ifndef INDEX_NODE_H
#define INDEX_NODE_H

const int NODE_FIELD_COUNT = 11;
const int MAX_KEYS = 5;

const int EMPTY_VALUE = -1;
const int LEAF_NODE = 0;
const int INTERNAL_NODE = 1;

struct IndexNode {
    int fields[NODE_FIELD_COUNT];
};

#endif
