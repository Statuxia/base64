#include <cstddef>
#include <string>
#include <vector>

std::string encode(const std::vector<std::byte> &);
std::vector<std::byte> decode(const std::string &);