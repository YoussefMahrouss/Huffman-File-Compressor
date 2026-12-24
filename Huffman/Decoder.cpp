#include <cstdio>
#include <fstream>
#include <iostream>
#include <string>

struct DecodeNode
{
    int symbol;          
    DecodeNode* left;   
    DecodeNode* right;  

    DecodeNode() : symbol(-1), left(nullptr), right(nullptr) {}
};

static void freeTree(DecodeNode* node)
{
    if (node == nullptr) return;
    freeTree(node->left);
    freeTree(node->right);
    delete node;
}

static bool insertCode(DecodeNode* root, const std::string& code, int symbol)
{
    DecodeNode* current = root;
    for (size_t i = 0; i < code.size(); i++)
    {
        if (code[i] != '0' && code[i] != '1') return false;
        DecodeNode*& next = (code[i] == '0') ? current->left : current->right;
        if (next == nullptr) next = new DecodeNode();
        current = next;
        if (current->symbol != -1) return false;   // another code is a prefix of this one
    }
    if (current == root || current->left || current->right) return false;
    current->symbol = symbol;
    return true;
}

