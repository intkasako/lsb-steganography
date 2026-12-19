#pragma once

#include <cstdint>
#include <string>
#include <vector>

// Header fields needed to find and check the pixels of a BMP file.
struct BmpInfo
{
    std::uint32_t pixel_offset; // where the pixels start in the file
    std::int32_t width;
    std::int32_t height;
    std::uint16_t bit_count; // bits per pixel
};

// Reads the whole file into `data`. Returns false on error.
bool read_file(const std::string &path, std::vector<char> &data);

// Writes `data` to a file, replacing it if it exists. Returns false on error.
bool write_file(const std::string &path, const std::vector<char> &data);

// Checks that `data` is a 24-bit BMP and fills `info`. Returns false on error.
bool read_bmp_info(const std::vector<char> &data, const std::string &path, BmpInfo &info);

void print_info(const std::string &path, const BmpInfo &info);
