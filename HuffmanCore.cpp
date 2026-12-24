// Note: AI-assisted implementation (MinHeap, frequency table, Huffman tree construction).
// Will be reviewed line-by-line by Youssef Mahrous before the project discussion.
#include "HuffmanCore.h"
#include <cstdio>

static void swapPointers(HuffmanNode*& a, HuffmanNode*& b) {
    HuffmanNode* temp = a;
    a = b;
    b = temp;
}

void MinHeap::init() {
    count = 0;
}

bool MinHeap::isEmpty() const {
    return count == 0;
}

int MinHeap::size() const {
    return count;
}

bool MinHeap::push(HuffmanNode* node) {
    if (count >= MAX_HEAP_SIZE || node == nullptr) {
        return false;
    }

    int idx = count;
    data[idx] = node;
    count++;

    // Sift up to keep smallest frequency at index 0
    while (idx > 0) {
        int parent = (idx - 1) / 2;
        if (data[idx]->freq < data[parent]->freq) {
            swapPointers(data[idx], data[parent]);
            idx = parent;
        } else {
            break;
        }
    }
    return true;
}

HuffmanNode* MinHeap::pop() {
    if (count == 0) {
        return nullptr;
    }

    HuffmanNode* minNode = data[0];
    count--;
    data[0] = data[count];

    // Sift down to restore min-heap property
    int idx = 0;
    while (true) {
        int left = 2 * idx + 1;
        int right = 2 * idx + 2;
        int smallest = idx;

        if (left < count && data[left]->freq < data[smallest]->freq) {
            smallest = left;
        }
        if (right < count && data[right]->freq < data[smallest]->freq) {
            smallest = right;
        }
        if (smallest != idx) {
            swapPointers(data[idx], data[smallest]);
            idx = smallest;
        } else {
            break;
        }
    }
    return minNode;
}

HuffmanNode* createNode(unsigned char ch, int freq, bool isLeaf,
                        HuffmanNode* left, HuffmanNode* right) {
    HuffmanNode* node = new HuffmanNode();
    node->ch = ch;
    node->freq = freq;
    node->isLeaf = isLeaf;
    node->left = left;
    node->right = right;
    return node;
}

void buildFrequencyFromBuffer(const unsigned char* buffer, int length, int freq[256]) {
    for (int i = 0; i < 256; i++) {
        freq[i] = 0;
    }
    if (buffer == nullptr || length <= 0) {
        return;
    }
    for (int i = 0; i < length; i++) {
        freq[buffer[i]]++;
    }
}

// MSVC SDLCheck rejects std::fopen; use fopen_s on Windows builds.
static FILE* openFileSafe(const char* filename, const char* mode) {
#ifdef _MSC_VER
    FILE* fp = nullptr;
    if (fopen_s(&fp, filename, mode) != 0) {
        return nullptr;
    }
    return fp;
#else
    return std::fopen(filename, mode);
#endif
}

bool buildFrequencyTable(const char* filename, int freq[256]) {
    for (int i = 0; i < 256; i++) {
        freq[i] = 0;
    }

    FILE* fp = openFileSafe(filename, "rb");
    if (fp == nullptr) {
        return false;
    }

    unsigned char buf[4096];
    std::size_t bytesRead = 0;
    while ((bytesRead = std::fread(buf, 1, sizeof(buf), fp)) > 0) {
        for (std::size_t i = 0; i < bytesRead; i++) {
            freq[buf[i]]++;
        }
    }

    std::fclose(fp);
    return true;
}

HuffmanNode* buildHuffmanTree(const int freq[256]) {
    MinHeap heap;
    heap.init();

    // Insert every byte that appears at least once
    for (int i = 0; i < 256; i++) {
        if (freq[i] > 0) {
            heap.push(createNode(static_cast<unsigned char>(i), freq[i], true));
        }
    }

    if (heap.isEmpty()) {
        return nullptr;
    }

    // Edge case: only one unique byte in the file
    if (heap.size() == 1) {
        HuffmanNode* only = heap.pop();
        return createNode(0, only->freq, false, only, nullptr);
    }

    // Repeatedly merge the two lowest-frequency nodes
    while (heap.size() > 1) {
        HuffmanNode* left = heap.pop();
        HuffmanNode* right = heap.pop();
        HuffmanNode* parent = createNode(0, left->freq + right->freq, false, left, right);
        heap.push(parent);
    }

    return heap.pop();
}

void freeHuffmanTree(HuffmanNode* root) {
    if (root == nullptr) {
        return;
    }
    freeHuffmanTree(root->left);
    freeHuffmanTree(root->right);
    delete root;
}

void printHuffmanCodes(const HuffmanNode* root, char code[256], int depth) {
    if (root == nullptr) {
        return;
    }

    if (root->isLeaf) {
        code[depth] = '\0';
        if (root->ch >= 32 && root->ch <= 126) {
            std::printf("  '%c' (freq=%d): %s\n", root->ch, root->freq, code);
        } else {
            std::printf("  0x%02X (freq=%d): %s\n", root->ch, root->freq, code);
        }
        return;
    }

    if (root->left != nullptr) {
        code[depth] = '0';
        printHuffmanCodes(root->left, code, depth + 1);
    }
    if (root->right != nullptr) {
        code[depth] = '1';
        printHuffmanCodes(root->right, code, depth + 1);
    }
}
