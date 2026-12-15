#ifndef INDEX_FILE_H
#define INDEX_FILE_H

#include <string>

using namespace std;

void CreateIndexFileFile(const string& filename, int numberOfRecords);

int InsertNewRecordAtIndex(const string& filename, int Key, int ByteOffset);

void DisplayIndexFileContent(const string& filename);

int SearchARecord(const string& filename, int RecordID);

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
