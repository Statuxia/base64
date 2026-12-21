#include <cstddef>
#include <vector>
#include <string>

std::string encode(const std::vector<std::byte>&);
std::vector<std::byte> decode(const std::string&);