// compress.h  -  Gohary
#ifndef COMPRESS_H
#define COMPRESS_H

#include <string>
#include "HuffmanCore.h"

// Writes <path>.com and <path>.cod using HuffmanCore.
bool compressFile(const std::string& path);

#endif
