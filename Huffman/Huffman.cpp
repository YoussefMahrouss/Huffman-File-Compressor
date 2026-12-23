#include <iostream>
#include <string>
using namespace std;

void compressFile(const string& path) {
    cout << "Compressing: " << path << endl;   // هيتملى بعدين (شغل يوسف وجوهري)
}

void decompressFile(const string& path) {
    cout << "Decompressing: " << path << endl; //دة شغلي  
}

int main(int argc, char* argv[]) {
    if (argc != 3) {
        cout << "Usage:\n  Application.exe -c inputfile\n  Application.exe -d filename\n";
        return 1;
    }
    string mode = argv[1];
    string file = argv[2];

    if (mode == "-c") compressFile(file);
    else if (mode == "-d") decompressFile(file);
    else {
        cout << "Unknown option: " << mode << endl;
        return 1;
    }
    return 0;
}