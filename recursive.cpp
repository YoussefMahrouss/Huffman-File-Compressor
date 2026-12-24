// recursive.cpp - Gohary (bonus: recursive compression up to 5 rounds)
// Note: AI-assisted code and fixes (error-path cleanup and fileSize guard).
// Files made:
//   X.com     final compressed data
//   X.cod     code table of round 1
//   X.cod2..  code tables of rounds 2 to 5
//   X.rounds  number of rounds
#include <cstdio>
#include <fstream>
#include <iostream>
#include <string>
#include "compress.h"
#include "recursive.h"
using namespace std;

const int MAX_ROUNDS = 5;

static string codName(const string& path, int r)
{
    string name = path + ".cod";
    if (r > 1) name += static_cast<char>('0' + r);
    return name;
}

static long long fileSize(const string& name)
{
    ifstream in(name.c_str(), ios::binary | ios::ate);
    if (!in) return -1;
    return static_cast<long long>(in.tellg());
}

bool compressRecursive(const string& path)
{
    if (!compressFile(path)) return false;
    int rounds = 1;
    string com = path + ".com";

    while (rounds < MAX_ROUNDS) {
        if (!compressFile(com)) return false;
        string newCom = com + ".com";
        string newCod = com + ".cod";

        long long newSize = fileSize(newCom);
        long long oldSize = fileSize(com);
        if (newSize < 0 || oldSize < 0 || newSize >= oldSize) {
            remove(newCom.c_str());
            remove(newCod.c_str());
            break;
        }

        rounds++;
        remove(com.c_str());
        if (rename(newCom.c_str(), com.c_str()) != 0) return false;
        remove(codName(path, rounds).c_str());
        if (rename(newCod.c_str(), codName(path, rounds).c_str()) != 0) return false;
    }

    ofstream info((path + ".rounds").c_str());
    info << rounds << "\n";
    cout << "Rounds: " << rounds << endl;
    return info.good();
}

// Undo one round: read comName using codFile and write outName.
static bool decodeRound(const string& comName, const string& codFile,
                        const string& outName)
{
    ifstream cod(codFile.c_str());
    long long size;
    int padding, stored, symbols;
    if (!(cod >> size >> padding >> stored >> symbols)) return false;

    HuffmanNode* root = createNode(0, 0, false);
    for (int i = 0; i < symbols; i++) {
        int ch;
        string code;
        if (!(cod >> ch >> code)) {
            freeHuffmanTree(root);
            return false;
        }
        HuffmanNode* node = root;
        for (size_t k = 0; k < code.length(); k++) {
            HuffmanNode*& next = (code[k] == '0') ? node->left : node->right;
            if (next == nullptr) next = createNode(0, 0, false);
            node = next;
        }
        node->ch = static_cast<unsigned char>(ch);
        node->isLeaf = true;
    }

    ifstream in(comName.c_str(), ios::binary);
    ofstream out(outName.c_str(), ios::binary);
    if (!in || !out) {
        freeHuffmanTree(root);
        return false;
    }

    long long written = 0;
    HuffmanNode* node = root;
    char c;
    // Stopping at the original size skips any trailing padding bits.
    while (written < size && in.get(c)) {
        if (stored == 1) {
            out.put(c);
            written++;
            continue;
        }
        for (int bit = 7; bit >= 0 && written < size; bit--) {
            node = (((unsigned char)c >> bit) & 1) ? node->right : node->left;
            if (node == nullptr) {
                freeHuffmanTree(root);
                return false;
            }
            if (node->isLeaf) {
                out.put(static_cast<char>(node->ch));
                written++;
                node = root;
            }
        }
    }

    freeHuffmanTree(root);
    return written == size && out.good();
}

bool decompressRecursive(const string& filename)
{
    string path = filename;
    if (path.length() > 4 && path.substr(path.length() - 4) == ".com")
        path = path.substr(0, path.length() - 4);

    ifstream info((path + ".rounds").c_str());
    int rounds;
    if (!(info >> rounds) || rounds < 1 || rounds > MAX_ROUNDS) return false;

    string current = path + ".com";
    for (int r = rounds; r >= 1; r--) {
        string output = path;
        if (r > 1) output = path + ".tmp" + static_cast<char>('0' + r);

        if (!decodeRound(current, codName(path, r), output)) return false;

        if (r < rounds) remove(current.c_str());
        current = output;
    }
    return true;
}
