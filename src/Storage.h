#pragma once
#include <fstream>
#include <string>

using String = std::string;
const int NODE_SIZE = 11;

bool readNode(std::fstream& file, int index, int node[]);
bool writeNode(std::fstream& file, int index, const int node[]);

int allocateNode(std::fstream& file);          
void freeNode(std::fstream& file, int index);