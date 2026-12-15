#include "../include/IndexNode.h"
#include "../include/Insertion.h"
#include <vector>
#include <algorithm>
#include <utility>

using namespace std;

bool insertIntoLeaf(Node& node, int key, int byteOffset) {
    if (node.flag()!= 0) {
        return false;
    }

    int count = node.count();
    if (count >= M) 
		return false;
    
    int position = 0;
    while (position < count && node.key(position) < key) {
        position++;
    }
    // MANUAL TRACE:
	// 3 7 10 -1 -1   
    // count = 3 position = 0
    // position(0) < count(3) && 3 < 8    -> position = 1
	// position(1) < count(3) && 7 < 8    -> position = 2
	// position(2) < count(3) && 10 < 8   -> false, exit loop
	// position = 2


    if (position < count && node.key(position) == key) 
		return false;

    for (int i = count; i > position; i--)
    {
        node.key(i) = node.key(i - 1);
        node.ref(i) = node.ref(i - 1);
    }
	// MANUAL TRACE:
    // 3 7 10 -1 -1 
	// count = 3, position = 2
	// i = 3, i > 2   node.fields[1 + (2 * 3)] = node.fields[1 + (2 * 2)] -> 3 7 10 10 -1
	//                node.fields[2 + (2 * 3)] = node.fields[2 + (2 * 2)] --> for the offset
	// i = 2, i > 2   false, exit loop (the position is ready to insert the new key and offset)
   
    node.key(position) = key;
    node.ref(position) = byteOffset;

    return true;
}

bool splitLeaf(const Node& oldNode, int key,int byteOffset,
                 Node& leftNode, Node& rightNode, 
                   int& leftMaxKey, int& rightMaxKey ) {

    if (oldNode.flag() != 0)
        return false;

    int count = oldNode.count();
    if (count != M) {
        return false;
    }

    vector<pair<int, int>> records;

    for (int i = 0; i < count; i++) {
        records.push_back({ oldNode.key(i), oldNode.ref(i) });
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

    leftNode.clear();
    rightNode.clear();

    leftNode.flag() = 0;
    rightNode.flag() = 0;

    int leftCount = static_cast<int>(records.size()) / 2;

    for (int i = 0; i < leftCount; i++) {
        leftNode.key(i) = records[i].first;
        leftNode.ref(i) = records[i].second;
    }
    // MANUAL TRACE:
    // Left Node: 3 7 8 -1 -1

    for (int i = leftCount; i < static_cast<int>(records.size()); i++) {
        int position = i - leftCount;

        rightNode.key(position) = records[i].first;
        rightNode.ref(position) = records[i].second;
    }
    // MANUAL TRACE:
    // Right Node: 10 14 24 -1 -1

    leftMaxKey = records[leftCount - 1].first;
    rightMaxKey = records.back().first;

    return true;
}