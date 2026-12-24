// compress.cpp  -  Gohary: generate the codes and compress
// Note: AI-assisted code and comments.
#include <iostream>
#include <fstream>
#include <string>
#include "compress.h"
using namespace std;

string codes[256];

void DFS(HuffmanNode* root, string currentCode)
{
    if (root == nullptr) return;               // empty file or missing child

    if (root->isLeaf) {
        codes[root->ch] = currentCode;
        return;
    }

    DFS(root->left, currentCode + "0");
    DFS(root->right, currentCode + "1");
}

void HuffmanCoding(HuffmanNode* root)
{
    for (int i = 0; i < 256; i++) codes[i] = "";
    DFS(root, "");
    for (int i = 0; i < 256; i++)
        if (codes[i] != "")
            cout << (char)i << ": " << codes[i] << endl;
}

bool writeCom(const char* inputName, const string& comName,
              long long& originalSize, long long& comSize, int& padding)
{
    ifstream in(inputName, ios::binary);
    if (!in) return false;
    ofstream out(comName.c_str(), ios::binary);
    if (!out) return false;

    unsigned char buffer = 0;
    int count = 0;
    originalSize = 0;
    comSize = 0;
    padding = 0;

    char c;
    while (in.get(c)) {
        originalSize++;
        string code = codes[(unsigned char)c];
        for (size_t i = 0; i < code.length(); i++) {
            buffer = (unsigned char)((buffer << 1) | (code[i] - '0'));
            count++;
            if (count == 8) {
                out.put((char)buffer);
                comSize++;
                buffer = 0;
                count = 0;
            }
        }
    }

    if (count > 0) {
        padding = 8 - count;
        buffer = (unsigned char)(buffer << padding);
        out.put((char)buffer);
        comSize++;
    }
    return out.good();
}
bool writeCod(const string& codName, long long originalSize, int padding)
{
    ofstream out(codName.c_str());
    if (!out) return false;

    int symbols = 0;
    for (int i = 0; i < 256; i++)
        if (codes[i] != "") symbols++;

    out << originalSize << "\n" << padding << "\n" << symbols << "\n";

    for (int i = 0; i < 256; i++)
        if (codes[i] != "")
            out << i << " " << codes[i] << "\n";

    return out.good();
}

bool compressFile(const char* inputName, HuffmanNode* root)
{
    HuffmanCoding(root);

    string comName = string(inputName) + ".com";
    string codName = string(inputName) + ".cod";

    long long originalSize, comSize;
    int padding;
    if (!writeCom(inputName, comName, originalSize, comSize, padding))
        return false;
    if (!writeCod(codName, originalSize, padding))
        return false;
    return comSize <= originalSize;
}
