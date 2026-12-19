#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

// Returns the least significant bit (0 or 1) of `byte`.
char get_lsb(char byte);

// Replaces the least significant bit of `byte` with `bit`.
void set_lsb(char &byte, char bit);

// How many characters fit in the bytes after `pixel_offset`.
std::size_t max_message_length(const std::vector<char> &data, std::uint32_t pixel_offset);

// Hides `message` in the last bit of each byte after `pixel_offset`.
// Each character uses 8 bytes. A signature is added before the message
// and a '\0' after it. Returns false if the message does not fit.
bool hide_message(std::vector<char> &data, std::uint32_t pixel_offset, const std::string &message);

// Rebuilds the message from the last bit of each byte, until a '\0'.
// Returns false if the signature is missing (no message found).
bool extract_message(const std::vector<char> &data, std::uint32_t pixel_offset, std::string &message);
