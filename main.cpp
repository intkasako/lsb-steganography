#include <iostream>
#include <fstream>
#include <string>
#include <cstdint>
#include <cstring>
#include <vector>

using std::cerr;
using std::cout;

constexpr int HEADER_SIZE = 54;

char get_lsb(char byte)
{
    return byte & 0x01;
}

void set_lsb(char &byte, char bit)
{
    byte = (byte & 0xFE) | (bit & 0x01);
}

void print_bits(char letter)
{
    for (int i = 7; i >= 0; i--)
    {
        cout << static_cast<int>(get_lsb(letter >> i));
    }
    cout << "\n";
}

void data_info(const std::string &file, std::uint32_t pixel_offset, std::int32_t width, std::int32_t height, std::uint16_t bit_count)
{
    cout << "file: " << file << "\n";
    cout << "pixel_offset: " << pixel_offset << "\n";
    cout << "width: " << width << "\n";
    cout << "height: " << height << "\n";
    cout << "bit count: " << bit_count << "\n";
}

int main()
{
    print_bits('H'); // temporary test: expected 01001000

    const std::string file = "chaewon_and_shiro.bmp";
    char buffer[HEADER_SIZE];

    std::ifstream input(file, std::ios::binary);

    if (!input)
    {
        cerr << "wasn't able to open " << file << "\n";
        return 1;
    }

    cout << "file opened.\n";

    input.read(buffer, sizeof(buffer));
    if (input.gcount() != sizeof(buffer))
    {
        cerr << "the " << file << " is too small.\n";
        return 1;
    }

    if (buffer[0] != 'B' || buffer[1] != 'M')
    {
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

    if (bit_count != 24)
    {
        cerr << "the " << file << " is not a 24-bit Bitmap file.\n"
             << "bit count: " << bit_count << "\n";
        return 1;
    }

    data_info(file, pixel_offset, width, height, bit_count);

    input.seekg(0, std::ios::end); //move the read position to the end of the file
    int size = input.tellg(); //get the current position of the read pointer, which is the size of the file
    cout << "file size: " << size << " bytes\n";
    input.seekg(0, std::ios::beg);

    std::vector<char> pixel_data(size);
    input.read(pixel_data.data(), pixel_data.size());

    if (input.gcount() != static_cast<std::streamsize>(pixel_data.size()))
    {
        cerr << "the " << file << " is too small.\n";
        return 1;
    }

    std::string message = "Hello!";
    message.push_back('\0');

    std::size_t bytes_needed = message.size() * 8;

    if (pixel_offset >= pixel_data.size())
    {
        cerr << "the pixel offset is too large.\n";
        return 1;
    }

    std::size_t available_bytes = pixel_data.size() - pixel_offset;

    if (bytes_needed > available_bytes)
    {
        cerr << "the message is too long to fit in the image.\n";
        return 1;
    }

    std::size_t pixel_index = pixel_offset;
    for (char letter : message)
    {

        for (int i = 7; i >= 0; --i)
        {
            char bit = get_lsb(letter >> i);
            set_lsb(pixel_data[pixel_index], bit);
            ++pixel_index;
        }
    }

    std::ofstream output("copy.bmp", std::ios::binary);
    output.write(pixel_data.data(), pixel_data.size());
    output.close();

    if (!output)
    {
        cerr << "wasn't able to write to copy.bmp\n";
        return 1;
    }
    else
    {
        cout << "copy.bmp created successfully.\n";
    }

    //capture the message from the image
    std::string file_encrypted = "copy.bmp";
    std::ifstream input_encrypted(file_encrypted, std::ios::binary);
    input_encrypted.seekg(pixel_offset, std::ios::beg);
    char byte = input_encrypted.get();
    std::vector<char> unencrypted_letter;
    int counter = 0;
    unsigned char letter = 0;
    std::string message_encrypted;

    while (true)
    {
        char bit = get_lsb(byte);
        letter = (letter << 1) | bit;
        byte = input_encrypted.get();
        
        counter++;
    
        if (counter == 8){
            if (letter == '\0'){
                break;
            }
            message_encrypted.push_back(letter);
            letter = 0;
            counter = 0;
        }
    }
    cout << message_encrypted << '\n';

    return 0;
}

