#pragma once
#include "../include/Storage.h"
#include "../include/IndexNode.h"
#include <fstream>
using namespace std;

bool readNode(std::fstream& file, int index, Node& node)
{
	file.clear();
	file.seekg(index * sizeof(node.d), ios::beg);
	file.read(reinterpret_cast<char*>(node.d),  sizeof(node.d));
	return file.good();
}

bool writeNode(std::fstream& file, int index, const Node& node)
{
	file.clear();
    file.seekp(index * sizeof(node.d), ios::beg);
	file.write(reinterpret_cast<const char*>(node.d), sizeof(node.d));
	return file.good();
}

int allocateNode(std::fstream& file)
{
	Node head;
	if (!readNode(file, 0, head)) return -1;
	int index = head.nextFree();
	if (index == -1) return -1; // No free nodes available

	Node node;

	if (!readNode(file, index, node)) return -1;
	head.nextFree() = node.nextFree();
	writeNode(file, 0, head);


	node.clear();
	writeNode(file, index, node);
	return index;
}

void freeNode(std::fstream& file, int index) {
	Node head;
	if (!readNode(file, 0, head)) return;
	Node node;
	if (!readNode(file, index, node)) return;
	node.nextFree() = head.nextFree();
	head.nextFree() = index;
	writeNode(file, index, node);
	writeNode(file, 0, head);
}


