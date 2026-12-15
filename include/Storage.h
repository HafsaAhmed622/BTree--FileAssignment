#pragma once
#include "IndexNode.h"
#include <fstream>

using namespace std;

bool readNode(fstream& file, int index, Node& node);
bool writeNode(fstream& file, int index, const Node& node);

int allocateNode(fstream& file);
void freeNode(fstream& file, int index);