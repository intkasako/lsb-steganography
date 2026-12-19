#include "bmp.hpp"

#include <cstring>
#include <fstream>
#include <iostream>

using std::cerr;
using std::cout;

// The first 54 bytes hold every header field this program reads.
constexpr std::size_t HEADER_SIZE = 54;

bool read_file(const std::string &path, std::vector<char> &data)
{
    std::ifstream input(path, std::ios::binary);
    if (!input)
    {
        cerr << "wasn't able to open " << path << "\n";
        return false;
    }

    input.seekg(0, std::ios::end);       // move the read position to the end
    std::streamoff size = input.tellg(); // position at the end = file size
    input.seekg(0, std::ios::beg);       // go back to the beginning

    if (size < 0)
    {
        cerr << "wasn't able to get the size of " << path << "\n";
        return false;
    }

    data.resize(static_cast<std::size_t>(size));
    input.read(data.data(), size);

    if (input.gcount() != size)
    {
        cerr << "wasn't able to read " << path << "\n";
        return false;
    }
    return true;
}

bool write_file(const std::string &path, const std::vector<char> &data)
{
    std::ofstream output(path, std::ios::binary);
    output.write(data.data(), static_cast<std::streamsize>(data.size()));
    output.close();

    if (!output)
    {
        cerr << "wasn't able to write to " << path << "\n";
        return false;
    }
    return true;
}

bool read_bmp_info(const std::vector<char> &data, const std::string &path, BmpInfo &info)
{
    if (data.size() < HEADER_SIZE)
    {
        cerr << "the " << path << " is too small.\n";
        return false;
    }

    if (data[0] != 'B' || data[1] != 'M')
    {
        cerr << "actually, " << path << " is not a Bitmap file.\n";
        return false;
    }

    // BMP numbers are little-endian, like x86 processors, so the bytes
    // can be copied straight into the integers.
    std::memcpy(&info.pixel_offset, &data[10], sizeof(info.pixel_offset));
    std::memcpy(&info.width, &data[18], sizeof(info.width));
    std::memcpy(&info.height, &data[22], sizeof(info.height));
    std::memcpy(&info.bit_count, &data[28], sizeof(info.bit_count));

    if (info.bit_count != 24)
    {
        cerr << "the " << path << " is not a 24-bit Bitmap file.\n"
             << "bit count: " << info.bit_count << "\n";
        return false;
    }

    if (info.pixel_offset >= data.size())
    {
        cerr << "the pixel offset of " << path << " is too large.\n";
        return false;
    }
    return true;
}

void print_info(const std::string &path, const BmpInfo &info)
{
    cout << "file: " << path << "\n";
    cout << "pixel offset: " << info.pixel_offset << "\n";
    cout << "width: " << info.width << "\n";
    cout << "height: " << info.height << "\n";
    cout << "bit count: " << info.bit_count << "\n";
}
