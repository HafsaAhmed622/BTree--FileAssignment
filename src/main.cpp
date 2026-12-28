#include "../include/IndexFile.h"
#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct Op {
    int key;
    int offset;
};

static void runExample() {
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

    cout << "--- index file ---" << endl;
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

static void printMenu() {
    cout << "\n1. Create index file"
         << "\n2. Insert record"
         << "\n3. Search record"
         << "\n4. Display index file"
         << "\n5. Run test example"
         << "\n0. Exit"
         << "\nEnter A Choice: ";
}

static int readInt() {
    int value;
    while (!(cin >> value)) {
        if (cin.eof()) exit(0);
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Please enter a whole number: ";
    }
    return value;
}

int main() {
    cout << "Modified B-Tree Assignment" << endl;

    string filename;
    cout << "Enter index file name: ";
    cin >> filename;

    while (true) {
        printMenu();
        int choice = readInt();
        if (choice == 0)
            break;

        if (choice == 1) {
            cout << "Number of records: ";
            int numberOfRecords = readInt();
            CreateIndexFileFile(filename, numberOfRecords);
            cout << "File created" << endl;
        }
        else if (choice == 2) {
            cout << "Key: ";
            int key = readInt();
            cout << "Byte offset: ";
            int offset = readInt();
            int node = InsertNewRecordAtIndex(filename, key, offset);
            if (node == -1)
                cout << "Insert failed" << endl;
            else
                cout << "Inserted into node " << node << endl;
        }
        else if (choice == 3) {
            cout << "Key: ";
            int key = readInt();
            int offset = SearchARecord(filename, key);
            if (offset == -1)
                cout << "Not found" << endl;
            else
                cout << "Byte offset: " << offset << endl;
        }
        else if (choice == 4) {
            DisplayIndexFileContent(filename);
        }
        else if (choice == 5) {
            runExample();
        }
        else {
            cout << "Unknown choice" << endl;
        }
    }
    return 0;
}