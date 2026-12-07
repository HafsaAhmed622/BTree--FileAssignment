#ifndef INDEX_FILE_H
#define INDEX_FILE_H

#include <string>

void CreateIndexFileFile(const std::string& filename,
                         int numberOfRecords);

int InsertNewRecordAtIndex(const std::string& filename,
                           int Key,
                           int ByteOffset);

void DisplayIndexFileContent(const std::string& filename);

int SearchARecord(const std::string& filename,
                  int RecordID);

#endif
