#ifndef RECURSIVE_H
#define RECURSIVE_H

#include <string>

// Repeatedly compress up to 5 rounds while the .com file keeps shrinking.
bool compressRecursive(const std::string& path);

// Undo all rounds saved in <filename>.rounds to restore the original file.
bool decompressRecursive(const std::string& filename);

#endif
