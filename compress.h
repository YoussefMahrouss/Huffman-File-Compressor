// compress.h  -  Gohary
#ifndef COMPRESS_H
#define COMPRESS_H

#include "HuffmanCore.h"

// Makes <inputName>.com and <inputName>.cod from Youssef's tree
bool compressFile(const char* inputName, HuffmanNode* root);

#endif
