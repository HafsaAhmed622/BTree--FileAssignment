#include "../include/IndexFile.h"

#include <iostream>

#include "Storage.h"

using namespace std;

void CreateIndexFileFile(const string &filename, int numberOfRecords) {
    fstream file(filename, ios::trunc | ios::binary | ios::out);
    if (!file) {
        cout << "Error opening file " << filename << endl;
    }
    for (int i = 0; i < numberOfRecords; i++) {
        Node node;
        if (i < numberOfRecords - 1) {
            node.nextFree()=i+1;
            writeNode(file, i, node);
        }
    }
}

void DisplayIndexFileContent(const string &filename) {
    fstream file(filename, ios::trunc | ios::binary | ios::out);
    if (!file) {
        cout << "Error opening file " << filename << endl;
    }
    Node node;
    for (int i = 0; readNode(file ,i ,node); i++) {
        for (int j = 0; j < NODE_INTS; j++) {
            cout << node.d[j] << " ";
        }
            cout<<endl;
    }
}
