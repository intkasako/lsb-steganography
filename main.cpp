#include <iostream>
#include <fstream>
#include <string>
#include <cstdint>

using std::cout;
using std::cerr;

const int8_t HEADER_SIZE = 54;


int main(){
    const std::string file = "chaewon_and_shiro.bmp";
    char buffer[HEADER_SIZE];
    
    std::ifstream input(file, std::ios::binary);

    if(!input) {
        cerr << "wasn't able to open " << file << ".\n";
        return 1;
    }

    cout << "file opened.\n";

    input.read(buffer, sizeof(buffer));
    if(input.gcount() != sizeof(buffer)) {
        cerr << "the "<< file << " is too small.\n";
        return 1;
    }

    if(buffer[0] != 'B' || buffer[1] != 'M'){
        cerr << "actually, " << file << " is not a Bitmap file.\n";
        return 1;
    }

    return 0;
}
