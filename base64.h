#include <cstddef>
#include <string>
#include <vector>

namespace base64 {
std::string encode(const std::vector<std::byte> &);
std::vector<std::byte> decode(const std::string &);
} // namespace base64