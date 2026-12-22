#pragma once

#include "linkedlist.h"
#include<string>
Node* buildHuffmanTree(Node*& head);
void gencode(Node* root, std::string code, std::string codes[]);
bool saveCodes(std::string filename, std::string Codes[], long long originalSize);
void freeTree(Node* root);


