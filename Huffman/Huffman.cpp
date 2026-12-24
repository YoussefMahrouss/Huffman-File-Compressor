#include <iostream>
#include <string>
#include "../recursive.h"

using namespace std;

bool compressFile(const string& path);
bool decompressFile(const string& path);

int main(int argc, char* argv[])
{
    if (argc != 3)
    {
        cout << "Usage:" << endl;
        cout << "Application.exe -c inputfile" << endl;
        cout << "Application.exe -d filename" << endl;
        cout << "Application.exe -rc inputfile   (recursive bonus)" << endl;
        cout << "Application.exe -rd filename    (recursive bonus)" << endl;

        return 1;
    }

    string mode = argv[1];
    string file = argv[2];

    bool result = false;

    if (mode == "-c")
    {
        result = compressFile(file);
    }
    else if (mode == "-d")
    {
        result = decompressFile(file);
    }
    else if (mode == "-rc")
    {
        result = compressRecursive(file);
    }
    else if (mode == "-rd")
    {
        result = decompressRecursive(file);
    }
    else
    {
        cout << "Unknown option: " << mode << endl;
        return 1;
    }

    if (result)
    {
        cout << "Done." << endl;
    }
    else
    {
        cout << "Operation failed." << endl;
    }

    return result ? 0 : 1;
}