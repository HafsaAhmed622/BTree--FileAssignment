#include "../include/IndexFile.h"
#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct Op {
    int key;
    int offset;
};

static void runPdfExample() {
    const string fname = "pdf_test.dat";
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
    cout << (bad == 0 ? "PDF example: PASSED" : "PDF example: FAILED") << endl;
}

static void printMenu() {
    cout << "\n1. Create index file"
         << "\n2. Insert record"
         << "\n3. Search record"
         << "\n4. Display index file"
         << "\n5. Run PDF example"
         << "\n0. Exit"
         << "\nEnter A Choice: ";
}

int main() {
    cout << "Modified B-Tree Assignment" << endl;

    string filename;
    cout << "Enter index file name: ";
    cin >> filename;

    int choice = 0;
    while (true) {
        printMenu();
        if (!(cin >> choice) || choice == 0)
            break;

        if (choice == 1) {
            int numberOfRecords;
            cout << "Number of records: ";
            cin >> numberOfRecords;
            CreateIndexFileFile(filename, numberOfRecords);
            cout << "File created" << endl;
        }
        else if (choice == 2) {
            int key, offset;
            cout << "Key: ";
            cin >> key;
            cout << "Byte offset: ";
            cin >> offset;
            int node = InsertNewRecordAtIndex(filename, key, offset);
            if (node == -1)
                cout << "Insert failed (duplicate key, full file, or missing file)" << endl;
            else
                cout << "Inserted into node " << node << endl;
        }
        else if (choice == 3) {
            int key;
            cout << "Key: ";
            cin >> key;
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
            runPdfExample();
        }
        else {
            cout << "Unknown choice" << endl;
        }
    }
    return 0;
}