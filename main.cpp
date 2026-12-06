#include <iostream>
#include <fstream>
#include <string>
#include <cstdint>
#include <cstring>

using std::cout;
using std::cerr;

constexpr int HEADER_SIZE = 54;

void data_info(const std::string& file, std::uint32_t pixel_offset, std::int32_t width, std::int32_t height, std::uint16_t bit_count){
    cout << "file: " << file << "\n";
    cout << "pixel_offset: " << pixel_offset << "\n";
    cout << "width: " << width << "\n";
    cout << "height: " << height << "\n";
    cout << "bit count: " << bit_count << "\n";
}

int main(){
    const std::string file = "chaewon_and_shiro.bmp";
    char buffer[HEADER_SIZE];
    
    std::ifstream input(file, std::ios::binary);

    if(!input) {
        cerr << "wasn't able to open " << file << "\n";
        return 1;
    }

    cout << "file opened.\n";

    input.read(buffer, sizeof(buffer));
    if(input.gcount() != sizeof(buffer)){
        cerr << "the "<< file << " is too small.\n";
        return 1;
    }

    if(buffer[0] != 'B' || buffer[1] != 'M') {
        cerr << "actually, " << file << " is not a Bitmap file.\n";
        return 1;
    }

    std::uint32_t pixel_offset;
    std::int32_t width;
    std::int32_t height;
    std::uint16_t bit_count;

    std::memcpy(&pixel_offset, &buffer[10], sizeof(pixel_offset));
    std::memcpy(&width, &buffer[18], sizeof(width));
    std::memcpy(&height, &buffer[22], sizeof(height));
    std::memcpy(&bit_count, &buffer[28], sizeof(bit_count));
    
    if(bit_count != 24) {
        cerr << "the " << file << " is not a 24-bit Bitmap file.\n" << 
                "bit count: " << bit_count << "\n";
        return 1;
    }

    data_info(file, pixel_offset, width, height, bit_count);

    return 0;
}
