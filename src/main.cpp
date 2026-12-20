#include "../include/IndexFile.h"
#include <iostream>
#include <vector>
using namespace std;

struct Op {
    int key;
    int offset;
};

static void ExampleTest() {
    const string fname = "test.dat";
    CreateIndexFileFile(fname, 10);

    vector<Op> ops = {
        {3, 12},  {7, 24},
        {10, 48}, {24, 60},
        {14, 72},{19, 84},
        {30, 96}, {15, 108},
        {1, 120}, {5, 132},
        {2, 144}, {8, 156},
        {9, 168}, {6, 180},
        {4, 192},{11, 204},
        {12, 216}, {13, 228},
        {17, 240}, {18, 252},
        {16, 264}, {0, 276}
    };

    for (const Op& op : ops) {
        if (InsertNewRecordAtIndex(fname, op.key, op.offset) == -1)
            cout << "INSERT FAILED: " << op.key << endl;
    }

    cout << "Index File " << endl;
    DisplayIndexFileContent(fname);

    int bad = 0;
    for (const Op& op : ops) {
        if (SearchARecord(fname, op.key) != op.offset) {
            cout << "WRONG search for " << op.key << endl;
            bad++;
        }
    }
    if (SearchARecord(fname, 20) != -1) {
        cout << "WRONG search for 20" << endl;
        bad++;
    }
    cout << (bad == 0 ? "Example: PASSED" : "Example: FAILED") << endl;
}

int main() {
    cout << "Modified B-Tree Assignment" << std::endl;
    ExampleTest();
    return 0;
}