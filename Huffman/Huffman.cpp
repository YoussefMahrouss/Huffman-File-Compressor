#include <iostream>
#include <string>
bool decompressFile(const std::string& path);
using namespace std;

void compressFile(const string& path) {
    cout << "Compressing: " << path << endl;   // هيتملى بعدين (شغل يوسف وجوهري)
}

int main(int argc, char* argv[]) {
    if (argc != 3) {
        cout << "Usage:\n  Application.exe -c inputfile\n  Application.exe -d filename\n";
        return 1;
    }
    string mode = argv[1];
    string file = argv[2];

    if (mode == "-c") compressFile(file);
    else if (mode == "-d") return decompressFile(file) ? 0 : 1;
    else {
        cout << "Unknown option: " << mode << endl;
        return 1;
    }
    return 0;
}