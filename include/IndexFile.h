#ifndef INDEX_FILE_H
#define INDEX_FILE_H

#include "IndexNode.h"
#include <fstream>
#include <string>
#include <vector>
using namespace std;

void CreateIndexFileFile(const string& filename, int numberOfRecords);
int InsertNewRecordAtIndex(const string& filename, int Key, int ByteOffset);
void DisplayIndexFileContent(const string& filename);

int chooseChildPos(Node& node, int target);
bool findLeaf(fstream& f, int target, vector<int>& path);
int SearchARecord(const string& filename, int RecordID);

#endif