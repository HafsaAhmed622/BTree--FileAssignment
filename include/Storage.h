#pragma once
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
using namespace std;
using String = string;
bool readNode(std::fstream& file, int index, Node& node);
bool writeNode(std::fstream& file, int index, const Node& node);

int allocateNode(std::fstream& file);
void freeNode(std::fstream& file, int index);