#pragma once
#include <fstream>
#include <string>

using namespace std;

using String = string;
const int NODE_SIZE = 11;

bool readNode(fstream& file, int index, int node[]);
bool writeNode(fstream& file, int index, const int node[]);

int allocateNode(fstream& file);
void freeNode(fstream& file, int index);