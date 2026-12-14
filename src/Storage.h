#pragma once
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
using namespace std;
using String = string;

const int M = 5;
const int NODE_INTS = 1 + 2 * M;
const int ROOT = 1;

struct Node {
    int d[NODE_INTS];
    Node() { clear(); }
    void clear() { for (int i = 0; i < NODE_INTS; i++) d[i] = -1; }
    int& flag() { return d[0]; }
    int& nextFree() { return d[1]; }
    int& key(int i) { return d[1 + 2 * i]; }
    int& ref(int i) { return d[2 + 2 * i]; }
    int count() { int n = 0; while (n < M && key(n) != -1) n++; return n; }
    int maxKey() { return key(count() - 1); }
};

bool readNode(std::fstream& file, int index, Node& node);
bool writeNode(std::fstream& file, int index, const Node& node);

int allocateNode(std::fstream& file);          
void freeNode(std::fstream& file, int index);