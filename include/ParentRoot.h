#pragma once
#include "IndexNode.h"
#include <fstream>
#include <vector>
using namespace std;

int nodesNeededForSplit(fstream& file, const vector<int>& path);
int countFreeNodes(fstream& file);
bool refreshAncestorKeys(fstream& file, const vector<int>& path, int level);
bool insertSeparatorIntoParent(fstream& file, const vector<int>& path, int level,
                               int leftMaxKey, int rightIndex, int rightMaxKey);
bool makeNewRoot(fstream& file, const Node& leftChild, const Node& rightChild,
                 int leftMaxKey, int rightMaxKey, int& leftIndex, int& rightIndex);