# Modified B-Tree Index

**File Management and Processing, Fall 2026: Assignment 2**

A C++ implementation of a modified B-tree index stored in a binary file. The index maps integer record keys to byte offsets in a separate data file. The program does not read the data file. It creates an index file, inserts keys with redistribution and splitting, searches for keys, and displays the file's contents.

## Project Information

| Item | Details |
|---|---|
| Language | C++17 |
| Storage | Binary file |

## Features

- **Index creation:** `CreateIndexFileFile` creates a binary index file with a header node and a linked list of free nodes. An existing file with the same name is overwritten.
- **Insertion:** `InsertNewRecordAtIndex` adds a key and byte offset to the tree and returns the node that stores the key, or -1 on failure. It:
  - keeps keys sorted within each node;
  - rejects duplicate keys;
  - redistributes keys to a sibling with free space before splitting a full leaf;
  - splits a full leaf and adds the new entry to its parent;
  - splits full internal nodes upward, and splits the root by moving both halves into new nodes, so the root stays at node 1 and the tree gains a level;
  - checks for enough free nodes before any split, so a split never stops partway through.
- **Search:** `SearchARecord` walks from the root to the correct leaf and returns the byte offset, or -1 if the key is not in the index.
- **Display:** `DisplayIndexFileContent` prints every node on its own line, with 11 integers per line.
- **Free-node management:** Unused nodes form a linked list that starts at node 0. `allocateNode` takes a node from the list. `freeNode` returns a node to it, but the program doesn't call it because deletion is not implemented.
- **Interactive menu:** `main.cpp` provides options to create a file, insert, search, display, and run the PDF example test.

## Index File Format

Each node contains 11 four-byte integers, so each node is 44 bytes. Node *n* begins at byte offset *n* × 44.

| Position | Meaning |
|---|---|
| 0 (flag) | `0` = leaf, `1` = internal node, `-1` = unused |
| 1 to 10 | Five key/pointer pairs. In a leaf, the key and the record's byte offset in the data file. In an internal node, the largest key under a child and the child's node number. Unused slots hold `-1`. |

Special nodes:

- **Node 0 (header):** Position 1 holds the number of the first free node, or -1 if none is free. It stores no data.
- **Node 1 (root):** The first node used. It stays unused (flag `-1`) until the first insertion.
- **Free nodes:** Flag `-1`, and position 1 holds the number of the next free node, or -1 at the end of the list.

Each node holds at most five keys (`M = 5`). `numberOfRecords` counts node 0, so a file created with `numberOfRecords = n` has `n - 1` usable nodes.

## Build

**Requirements:** a C++17 compiler (GCC/MinGW, Clang, or MSVC) and CMake 3.13 or newer.

Run the program:

- Single-configuration generators (for example, MinGW Makefiles or Ninja): `./build/BTreeAssignment` (`build\BTreeAssignment.exe` on Windows).
- Visual Studio generator: `build\Debug\BTreeAssignment.exe`.

## Usage

When the program starts, it asks for the index file name. Every menu option works on that file.

```
Modified B-Tree Assignment
Index file name: test.dat

1. Create index file
2. Insert record
3. Search record
4. Display index file
5. Run PDF example
0. Exit
Choice:
```

| Option | Input | Result |
|---|---|---|
| 1. Create index file | Number of records, including the header node | Creates the file, or overwrites it if the name exists |
| 2. Insert record | Key, byte offset | Prints the node number where the key was stored, or a failure message |
| 3. Search record | Key | Prints the byte offset, or `Not found` |
| 4. Display index file | None | Prints every node, one per line |
| 5. Run Example | None | Runs the test described under Testing |
| 0. Exit | None | Ends the program |

Options 2 to 4 require an existing file and never create one. For a new file name, run option 1 first.

**Example session:**

```
Choice: 1
Number of records: 10
File created
Choice: 2
Key: 3
Byte offset: 12
Inserted into node 1
```

## Testing

Option 5 runs the PDF example, which:

1. creates a 10-record index file;
2. inserts the 22 records from the assignment, in order;
3. prints the final index file;
4. searches for every inserted key and for key 20, which was never inserted;
5. prints `PDF example: PASSED` if every answer is correct.

The printed index file should match the final table in the assignment (PDF page 9), with one difference. The assignment's insert list gives the offset for key 30 as 96, but its tables show 196. This program uses 96, so the row for key 30 reads `30 96`.

Expected output:

```
--- index file ---
-1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1
1 10 8 30 9 -1 -1 -1 -1 -1 -1
0 0 276 1 120 2 144 -1 -1 -1 -1
0 11 204 12 216 13 228 14 72 15 108
0 6 180 7 24 8 156 9 168 10 48
0 16 264 17 240 18 252 -1 -1 -1 -1
0 19 84 24 60 30 96 -1 -1 -1 -1
0 3 12 4 192 5 132 -1 -1 -1 -1
1 2 2 5 7 10 4 -1 -1 -1 -1
1 15 3 18 5 30 6 -1 -1 -1 -1
Example: PASSED
```

The example covers redistribution, leaf splits, parent updates, and a root split. It does not split a non-root internal node, so randomized tests are recommended for that case.

## Team Responsibilities

| Member | Responsibility | Main files |
|---|---|---|
| 1 | File management: node reading and writing, free list, index creation and display | `Storage.cpp`, `IndexFile.cpp`, `IndexNode.h` |
| 2 | Search and navigation: root-to-leaf traversal, child selection, search | `Search.cpp` |
| 3 | Leaf insertion and split | `Insertion.cpp` |
| 4 | Redistribution between sibling nodes | `Redistribution.cpp` |
| 5 | Parent, root, and tree management, and the insertion flow | `ParentRoot.cpp`, `InsertNewRecordAtIndex` in `IndexFile.cpp` |

## Project Structure

| Path | Purpose |
|---|---|
| `CMakeLists.txt` | Build configuration |
| `include/IndexFile.h` | Public functions: create, insert, display, search |
| `include/IndexNode.h` | `Node` structure and constants (`M`, `NODE_INTS`, `ROOT`) |
| `include/Storage.h` | Reading, writing, and allocating nodes |
| `include/Insertion.h` | Leaf insertion and leaf splitting |
| `include/Redistribution.h` | Redistribution between sibling nodes |
| `include/ParentRoot.h` | Parent updates, internal splits, and root splits |
| `src/IndexFile.cpp` | Create, display, and insertion entry point |
| `src/Storage.cpp` | Node reading, writing, allocation, and freeing |
| `src/Insertion.cpp` | Leaf insertion and split |
| `src/Redistribution.cpp` | Redistribution with siblings |
| `src/ParentRoot.cpp` | Parent updates, split propagation, and root split |
| `src/Search.cpp` | Child selection, leaf search, and `SearchARecord` |
| `src/main.cpp` | Menu and PDF example test |


