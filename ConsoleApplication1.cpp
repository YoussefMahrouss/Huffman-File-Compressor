#include <iostream>
#include <string>
#include <unordered_map>
using namespace std;

struct Node {
    char character;
    Node* left;
    Node* right;
};

unordered_map<char, string> codes;

void DFS(Node* root, string currentCode) {

    if (root == nullptr) {
        return;
    }

    if (root->left == nullptr && root->right == nullptr) {

        if (currentCode == "") {
            currentCode = "0";
        }

        codes[root->character] = currentCode;

        return;
    }

    DFS(root->left, currentCode + "0");

    DFS(root->right, currentCode + "1");
}

void HuffmanCoding(Node* root) {

    codes.clear();
    string currentCode = "";

    DFS(root, currentCode);
    for (auto element : codes) {
        cout << element.first << ": ";
        cout << element.second << endl;
    }
}