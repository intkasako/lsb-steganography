#include <iostream>
#include <fstream>
#include <string>

using namespace std;



int main(){
    const string file = "chaewon_and_shiro.bmp";
    ifstream input(file, ios::binary);

    if(!input) {
        cerr << "wasn't able to open " << file << "\n";
        return 1;
    }

    cout << "file opened.\n";
    return 0;
}
