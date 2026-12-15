#include "../include/IndexNode.h"
#include "../include/IndexNode.h"
#include <vector>
#include <algorithm>
#include <utility>

using namespace std;

bool insertIntoLeaf(IndexNode& node, int key, int byteOffset) {
    if (node.fields[0] != LEAF_NODE) {
        return false;
    }

    int count = 0;
    for (int i = 0; i < MAX_KEYS; i++) {
        int keyPosition = 1 + (2 * i);

        if (node.fields[keyPosition] != EMPTY_VALUE)
            count++;
    }

    if (count == MAX_KEYS)
        return false;
    
    int position = 0;
    while (position < count && node.fields[1 + (2 * position)] < key) {
        position++;
    }

    // MANUAL TRACE:
	// 3 7 10 -1 -1   
    // count = 3 position = 0
    // position(0) < count(3) && 3 < 8    -> position = 1
	// position(1) < count(3) && 7 < 8    -> position = 2
	// position(2) < count(3) && 10 < 8   -> false, exit loop
	// position = 2


    if (position < count && node.fields[1 + (2 * position)] == key) 
		return false;

    for (int i = count; i > position; i--)
    {
        node.fields[1 + (2 * i)] =
            node.fields[1 + (2 * (i - 1))];

        node.fields[2 + (2 * i)] =
            node.fields[2 + (2 * (i - 1))];
    }
	// MANUAL TRACE:
    // 3 7 10 -1 -1 
	// count = 3, position = 2
	// i = 3, i > 2   node.fields[1 + (2 * 3)] = node.fields[1 + (2 * 2)] -> 3 7 10 10 -1
	//                node.fields[2 + (2 * 3)] = node.fields[2 + (2 * 2)] --> for the offset
	// i = 2, i > 2   false, exit loop (the position is ready to insert the new key and offset)
   
    node.fields[1 + (2 * position)] = key;
    node.fields[2 + (2 * position)] = byteOffset;

    return true;
}

bool splitLeaf( const IndexNode& oldNode, int key,int byteOffset,
                 IndexNode& leftNode, IndexNode& rightNode, 
                   int& leftMaxKey, int& rightMaxKey ) {

    // Step 1: Check if oldNode is a Leaf
    if (oldNode.fields[0] != LEAF_NODE) 
        return false;

    
    // Step 2: Create a temporary vector

    vector<pair<int, int>> records;

    for (int i = 0; i < MAX_KEYS; i++) {
        int keyPosition = 1 + (2 * i);
        int offsetPosition = 2 + (2 * i);

        int keyValue = oldNode.fields[keyPosition];
        int offsetValue = oldNode.fields[offsetPosition];

        if (keyValue == EMPTY_VALUE || offsetValue == EMPTY_VALUE) 
            return false;
        
        records.push_back({ keyValue, offsetValue });
    }
	// MANUAL TRACE:
	// oldNode: 3 7 10 14 24  
    // --> records: [(3, offset1), (7, offset2), (10, offset3), (14, offset4), (24, offset5)]
    
    records.push_back({ key, byteOffset });
	// MANUAL TRACE:
	// the new value = (8, offset4) 
	// records: [(3, offset1), (7, offset2), (10, offset3), (14, offset4), (24, offset5) (8, offset4)] 

    sort(records.begin(), records.end());
    // MANUAL TRACE: 
    // records: [(3, offset1), (7, offset2), (8, offset6), (10, offset3), (14, offset4), (24, offset5)] 

    for (int i = 1; i < records.size(); i++) {
        if (records[i].first == records[i - 1].first)
            return false;
    }

    for (int i = 0; i < NODE_FIELD_COUNT; i++) {
        leftNode.fields[i] = EMPTY_VALUE;
        rightNode.fields[i] = EMPTY_VALUE;
    }

    leftNode.fields[0] = LEAF_NODE;
    rightNode.fields[0] = LEAF_NODE;
    int leftCount = records.size() / 2;

    for (int i = 0; i < leftCount; i++)
    {
        leftNode.fields[1 + (2 * i)] = records[i].first;
        leftNode.fields[2 + (2 * i)] = records[i].second;
    }
	// MANUAL TRACE:
	// Left Node: 3 7 8 -1 -1

    for (int i = leftCount; i < records.size(); i++) {
        int position = i - leftCount;

        rightNode.fields[1 + (2 * position)] = records[i].first;
        rightNode.fields[2 + (2 * position)] = records[i].second;
    }
    // MANUAL TRACE:
	// Right Node: 10 14 24 -1 -1

    leftMaxKey = records[leftCount - 1].first;
    rightMaxKey = records.back().first;

    return true;

}