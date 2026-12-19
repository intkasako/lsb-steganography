#include <iostream>
#include <string>
#include <vector>

#include "bmp.hpp"
#include "lsb.hpp"

using std::cerr;
using std::cout;

void print_usage()
{
    cerr << "usage:\n"
         << "  lsb info <image.bmp>\n"
         << "  lsb hide <input.bmp> <output.bmp> \"message\"\n"
         << "  lsb extract <image.bmp>\n";
}

// Reads a BMP file and checks its header. Returns false on error.
bool load_bmp(const std::string &path, std::vector<char> &data, BmpInfo &info)
{
    return read_file(path, data) && read_bmp_info(data, path, info);
}

int run_info(const std::string &path)
{
    std::vector<char> image;
    BmpInfo info;
    if (!load_bmp(path, image, info))
    {
        return 1;
    }

    print_info(path, info);
    cout << "capacity: " << max_message_length(image, info.pixel_offset) << " characters\n";
    return 0;
}

int run_hide(const std::string &input_path, const std::string &output_path, const std::string &message)
{
    std::vector<char> image;
    BmpInfo info;
    if (!load_bmp(input_path, image, info))
    {
        return 1;
    }

    if (!hide_message(image, info.pixel_offset, message) || !write_file(output_path, image))
    {
        return 1;
    }

    cout << "hidden " << message.size() << " characters in " << output_path << "\n";
    return 0;
}

int run_extract(const std::string &path)
{
    std::vector<char> image;
    BmpInfo info;
    std::string message;
    if (!load_bmp(path, image, info) || !extract_message(image, info.pixel_offset, message))
    {
        return 1;
    }

    cout << message << "\n";
    return 0;
}

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        print_usage();
        return 1;
    }

    const std::string command = argv[1];

    if (command == "info" && argc == 3)
    {
        return run_info(argv[2]);
    }
    if (command == "hide" && argc == 5)
    {
        return run_hide(argv[2], argv[3], argv[4]);
    }
    if (command == "extract" && argc == 3)
    {
        return run_extract(argv[2]);
    }

    print_usage();
    return 1;
}
