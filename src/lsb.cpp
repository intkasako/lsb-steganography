#include "lsb.hpp"

#include <iostream>

// Hidden before every message, like the "BM" at the start of a BMP file.
// Without it, any image would "contain" random garbage.
const std::string SIGNATURE = "LSB:";

char get_lsb(char byte)
{
    return byte & 0x01;
}

void set_lsb(char &byte, char bit)
{
    byte = (byte & 0xFE) | (bit & 0x01);
}

std::size_t max_message_length(const std::vector<char> &data, std::uint32_t pixel_offset)
{
    if (pixel_offset >= data.size())
    {
        return 0;
    }

    std::size_t characters = (data.size() - pixel_offset) / 8;

    // Room is reserved for the signature and the '\0' that marks the end.
    std::size_t reserved = SIGNATURE.size() + 1;
    return characters > reserved ? characters - reserved : 0;
}

bool hide_message(std::vector<char> &data, std::uint32_t pixel_offset, const std::string &message)
{
    std::size_t max_length = max_message_length(data, pixel_offset);
    if (message.size() > max_length)
    {
        std::cerr << "the message is too long: " << message.size()
                  << " characters, the image fits " << max_length << ".\n";
        return false;
    }

    const std::string to_hide = SIGNATURE + message + '\0';

    std::size_t index = pixel_offset;
    for (char letter : to_hide)
    {
        // From the most significant bit (7) to the least (0).
        for (int i = 7; i >= 0; i--)
        {
            set_lsb(data[index], get_lsb(letter >> i));
            index++;
        }
    }
    return true;
}

bool extract_message(const std::vector<char> &data, std::uint32_t pixel_offset, std::string &message)
{
    message.clear();
    char letter = 0;
    int bits_read = 0;

    for (std::size_t index = pixel_offset; index < data.size(); index++)
    {
        // Push the bits in from the right, in the same order they were hidden.
        letter = (letter << 1) | get_lsb(data[index]);
        bits_read++;

        if (bits_read == 8)
        {
            if (letter == '\0')
            {
                break;
            }
            message.push_back(letter);
            letter = 0;
            bits_read = 0;
        }
    }

    // A real message starts with the signature. Anything else is just
    // the natural bits of the image.
    if (message.compare(0, SIGNATURE.size(), SIGNATURE) != 0)
    {
        std::cerr << "no hidden message found.\n";
        message.clear();
        return false;
    }

    message.erase(0, SIGNATURE.size());
    return true;
}
