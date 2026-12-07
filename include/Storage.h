#ifndef STORAGE_H
#define STORAGE_H

#include <fstream>
#include "IndexNode.h"

bool readNode(std::fstream& file,
              int nodeIndex,
              IndexNode& node);

bool writeNode(std::fstream& file,
               int nodeIndex,
               const IndexNode& node);

int allocateNode(std::fstream& file);

void releaseNode(std::fstream& file,
                 int nodeIndex);

#endif
