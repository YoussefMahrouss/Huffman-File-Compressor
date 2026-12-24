#ifndef HUFFMAN_CORE_H
#define HUFFMAN_CORE_H

// Note: AI-assisted structure and comments (reviewed and understood by Youssef Mahrous)
// Node used in the Huffman binary tree (No STL used)
struct HuffmanNode {
    unsigned char ch;
    int freq;
    HuffmanNode* left;
    HuffmanNode* right;
    bool isLeaf;
};

// Fixed-capacity array-based Min-Heap of HuffmanNode pointers
// Max distinct bytes = 256 -> max total nodes in Huffman tree = 511
const int MAX_HEAP_SIZE = 512;

struct MinHeap {
    HuffmanNode* data[MAX_HEAP_SIZE];
    int count;

    void init();
    bool isEmpty() const;
    int size() const;
    bool push(HuffmanNode* node);
    HuffmanNode* pop();
};

// Create a new HuffmanNode on the heap
HuffmanNode* createNode(unsigned char ch, int freq, bool isLeaf,
                        HuffmanNode* left = nullptr, HuffmanNode* right = nullptr);

// Count byte frequencies from an in-memory buffer into freq[256]
void buildFrequencyFromBuffer(const unsigned char* buffer, int length, int freq[256]);

// Count byte frequencies from a file (binary mode) into freq[256]
// Returns false if the file cannot be opened.
bool buildFrequencyTable(const char* filename, int freq[256]);

// Build the Huffman Tree from freq[256] using MinHeap
// Returns nullptr if all frequencies are 0.
HuffmanNode* buildHuffmanTree(const int freq[256]);

// Free all dynamically allocated nodes in the Huffman Tree
void freeHuffmanTree(HuffmanNode* root);

// Print generated binary codes for debugging/verification (preorder DFS)
void printHuffmanCodes(const HuffmanNode* root, char code[256], int depth = 0);

#endif // HUFFMAN_CORE_H
