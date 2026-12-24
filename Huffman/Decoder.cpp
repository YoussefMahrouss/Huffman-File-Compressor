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
// Reads the code table and rebuilds the decoding tree.
static bool readCodeFile(const std::string& path, unsigned long long& originalSize,
    bool& stored, DecodeNode* root)
{
    std::ifstream in(path.c_str(), std::ios::binary);
    if (!in) return false;

    int padding = 0, storedFlag = 0, count = 0;
    if (!(in >> originalSize >> padding >> storedFlag >> count)) return false;
    if (padding < 0 || padding > 7 || count < 0 || count > 256) return false;
    if (storedFlag != 0 && storedFlag != 1) return false;
    stored = (storedFlag == 1);

    for (int i = 0; i < count; i++)
    {
        int symbol;
        std::string code;
        if (!(in >> symbol >> code)) return false;
        if (symbol < 0 || symbol > 255) return false;
        if (!insertCode(root, code, symbol)) return false;
    }
    return true;
}

// Writes exactly originalSize bytes; the padding bits are never decoded.
static bool decodeData(std::ifstream& in, std::ofstream& out,
    unsigned long long originalSize, bool stored, DecodeNode* root)
{
    unsigned long long written = 0;
    DecodeNode* current = root;
    char c;

    while (written < originalSize && in.get(c))
    {
        if (stored)
        {
            out.put(c);
            written++;
            continue;
        }

        unsigned char byte = static_cast<unsigned char>(c);
        for (int bit = 7; bit >= 0 && written < originalSize; bit--)   // high bit first
        {
            current = ((byte >> bit) & 1) ? current->right : current->left;
            if (current == nullptr) return false;
            if (current->symbol != -1)
            {
                out.put(static_cast<char>(current->symbol));
                written++;
                current = root;
            }
        }
    }
    return written == originalSize && out.good();
}

bool decompressFile(const std::string& path)
{
    std::string name = path;
    if (name.size() > 4 && name.compare(name.size() - 4, 4, ".com") == 0)
        name.erase(name.size() - 4);

    DecodeNode* root = new DecodeNode();
    unsigned long long originalSize = 0;
    bool stored = false;

    if (!readCodeFile(name + ".cod", originalSize, stored, root))
    {
        std::cerr << "Cannot read " << name << ".cod (missing or damaged).\n";
        freeTree(root);
        return false;
    }

    std::ifstream in((name + ".com").c_str(), std::ios::binary);
    if (!in)
    {
        std::cerr << "Cannot open " << name << ".com\n";
        freeTree(root);
        return false;
    }

    // Write to a temporary file so a damaged input never destroys an existing file.
    std::string temp = name + ".tmp";
    std::ofstream out(temp.c_str(), std::ios::binary);
    bool ok = out && decodeData(in, out, originalSize, stored, root);
    out.close();
    freeTree(root);

    if (ok)
    {
        std::remove(name.c_str());
        ok = std::rename(temp.c_str(), name.c_str()) == 0;
    }
    if (!ok)
    {
        std::remove(temp.c_str());
        std::cerr << "Decompression failed.\n";
    }
    return ok;
}

