#include "../include/Storage.h"
#include "../include/IndexFile.h"

using namespace std;

int chooseChildPos(Node& node, int target) {
    int count = node.count();
    if (count == 0)
        return -1;

    for (int i = 0; i < count; i++) {
        if (target <= node.key(i))
            return i;
    }
    return count - 1;
}

bool findLeaf(fstream& f, int target, vector<int>& path) {
   path.clear();
   int current=1;
   Node node;
   while (true) {
      if (!readNode(f, current, node)) {
         return false;
      }
      if (node.flag()==-1) {
         return false;
      }
      path.push_back(current);
      if (node.flag()==0) {
         return true;
      }
      current=node.ref(chooseChildPos(node, target));
   }
}

int SearchARecord(const string& filename, int RecordID) {
  fstream file(filename, ios::in | ios::binary);
   if (!file) {
      return -1;
   }
   vector<int> path;
   if (!findLeaf(file, RecordID, path)) {
      return -1;
   }
   Node node;
   if (!readNode(file, path.back(), node)) {
      return -1;
   }

   for (int i = 0; i < node.count(); i++) {
      if (node.key(i)==RecordID) {
         return node.ref(i);
      }
   }
   return -1;
}

