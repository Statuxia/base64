#include <cstddef>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace base64 {
std::string encode(const std::span<const std::byte>);
std::vector<std::byte> decode(const std::string_view);
} // namespace base64