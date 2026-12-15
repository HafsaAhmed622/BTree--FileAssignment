#include "../include/IndexFile.h"
#include "../include/Storage.h"
#include <iostream>

using namespace std;

void CreateIndexFileFile(const string& filename, int numberOfRecords) {
    fstream file(filename, ios::out | ios::binary | ios::trunc);
    if (!file) {
        cout << "Error opening file " << filename << endl;
        return;
    }
    for (int i = 0; i < numberOfRecords; i++) {
        Node node;
        if (i < numberOfRecords - 1)
            node.nextFree() = i + 1;
        else
            node.nextFree() = -1;

        writeNode(file, i, node);
    }
    file.close();
}

void DisplayIndexFileContent(const string &filename) {
    fstream file(filename, ios::binary | ios::in);
    if (!file) {
        cout << "Error opening file " << filename << endl;
        return;
    }
    Node node;
    for (int i = 0; readNode(file ,i ,node); i++) {
        for (int j = 0; j < NODE_INTS; j++) {
            cout << node.d[j] << " ";
        }
            cout<<endl;
    }
}
