// Note: AI-assisted test harness for verifying HuffmanCore (no STL used).
#include "HuffmanCore.h"
#include <cstdio>
#include <cstring>

int main() {
    // Test 1: Normal multi-character string
    const char* sample = "abracadabra";
    int freq[256];
    buildFrequencyFromBuffer(reinterpret_cast<const unsigned char*>(sample),
                             static_cast<int>(std::strlen(sample)), freq);

    std::printf("=== Test 1: \"%s\" ===\n", sample);
    std::printf("Frequency table (non-zero entries):\n");
    for (int i = 0; i < 256; i++) {
        if (freq[i] > 0) {
            std::printf("  '%c': %d\n", static_cast<char>(i), freq[i]);
        }
    }

    HuffmanNode* root = buildHuffmanTree(freq);
    char code[256];
    std::printf("Huffman codes:\n");
    printHuffmanCodes(root, code);
    std::printf("Root total freq = %d (expected %d)\n",
                root ? root->freq : 0, static_cast<int>(std::strlen(sample)));
    freeHuffmanTree(root);

    // Test 2: Edge case - single unique character
    const char* single = "aaaaa";
    buildFrequencyFromBuffer(reinterpret_cast<const unsigned char*>(single),
                             static_cast<int>(std::strlen(single)), freq);
    std::printf("\n=== Test 2: \"%s\" (single char edge case) ===\n", single);
    HuffmanNode* singleRoot = buildHuffmanTree(freq);
    printHuffmanCodes(singleRoot, code);
    std::printf("Root total freq = %d (expected 5)\n", singleRoot ? singleRoot->freq : 0);
    freeHuffmanTree(singleRoot);

    return 0;
}
