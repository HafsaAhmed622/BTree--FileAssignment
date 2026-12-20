#pragma once

using namespace std;

const int M = 5;
const int NODE_INTS = 1 + 2 * M;
const int ROOT = 1;

struct Node {
    int d[NODE_INTS];
    Node() { clear(); }
    void clear() {
        for (int i = 0; i < NODE_INTS; i++) 
            d[i] = -1; 
    }
    int& flag() { return d[0]; }
    int flag() const { return d[0]; }

    int& nextFree() { return d[1]; }
    int nextFree() const { return d[1]; }

    int& key(int i) { return d[1 + 2 * i]; }
    int key(int i) const { return d[1 + 2 * i]; }

    int& ref(int i) { return d[2 + 2 * i]; }
    int ref(int i) const { return d[2 + 2 * i]; }

    int count() const { int n = 0; while (n < M && key(n) != -1) n++; return n; }
    int maxKey() const {
        int c = count();
        if (c == 0) return -1;
        return key(c-1); }
};