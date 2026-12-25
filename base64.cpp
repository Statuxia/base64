#include "base64.h"
#include <algorithm>
#include <array>
#include <cstddef>
#include <optional>
#include <span>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

constexpr std::string_view ALPHABET{
    "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/"};
constexpr char PADDING{'='};
constexpr std::byte ZERO_BITS_MASK{0b0000'0000};
constexpr std::byte LOW_2_BITS_MASK{0b0000'0011};
constexpr std::byte LOW_4_BITS_MASK{0b0000'1111};
constexpr std::byte LOW_6_BITS_MASK{0b0011'1111};

struct decode_result {
    std::array<std::byte, 3> bytes{};
    std::size_t size;
    bool has_padding;
};

namespace {
std::optional<std::byte> convert_to_byte_holder(const char *c);
std::optional<std::byte> convert_to_byte_holder(const char *c, bool no_padding);

std::string encode_group(const std::span<const std::byte> bytes) {
    if (bytes.empty() || bytes.size() > 3) {
        throw std::invalid_argument("group size must be between 1 and 3");
    }

    const std::optional<std::byte> group1 =
        std::optional<std::byte>{bytes[0] >> 2};
    const std::optional<std::byte> group2 = std::optional<std::byte>{
        ((bytes[0] & LOW_2_BITS_MASK) << 4) |
        (bytes.size() < 2 ? ZERO_BITS_MASK : bytes[1] >> 4)};
    const std::optional<std::byte> group3 = bytes.size() < 2
        ? std::nullopt
        : std::optional<std::byte>{
              ((bytes[1] & LOW_4_BITS_MASK) << 2) |
              (bytes.size() < 3 ? ZERO_BITS_MASK : bytes[2] >> 6)};
    const std::optional<std::byte> group4 = bytes.size() < 3
        ? std::nullopt
        : std::optional<std::byte>{bytes[2] & LOW_6_BITS_MASK};

    std::string encoded;
    encoded.push_back(ALPHABET[std::to_integer<int>(group1.value())]);
    encoded.push_back(ALPHABET[std::to_integer<int>(group2.value())]);
    encoded.push_back(!group3.has_value()
                          ? PADDING
                          : ALPHABET[std::to_integer<int>(group3.value())]);
    encoded.push_back(!group4.has_value()
                          ? PADDING
                          : ALPHABET[std::to_integer<int>(group4.value())]);
    return encoded;
}

decode_result decode_group(const std::span<const char> chars) {
    if (chars.size() != 4) {
        throw std::invalid_argument("group size must be 4");
    }

    std::optional<std::byte> group1 = convert_to_byte_holder(&chars[0], true);
    std::optional<std::byte> group2 = convert_to_byte_holder(&chars[1], true);
    std::optional<std::byte> group3;
    std::optional<std::byte> group4;
    bool has_padding{!group2.has_value()};

    if (chars[2] == PADDING) {
        has_padding = true;
        group3 = std::nullopt;
    } else if (has_padding) {
        throw std::invalid_argument("char after padding");
    } else {
        group3 = convert_to_byte_holder(&chars[2]);
    }

    if (chars[3] == PADDING) {
        has_padding = true;
        group4 = std::nullopt;
    } else if (has_padding) {
        throw std::invalid_argument("char after padding");
    } else {
        group4 = convert_to_byte_holder(&chars[3]);
    }

    if (!group3.has_value()) {
        if ((group2.value() & LOW_4_BITS_MASK) != ZERO_BITS_MASK) {
            throw std::invalid_argument("non-canonical base64 string");
        }
    } else if (!group4.has_value()) {
        if ((group3.value() & LOW_2_BITS_MASK) != ZERO_BITS_MASK) {
            throw std::invalid_argument("non-canonical base64 string");
        }
    }

    const std::byte byte1 = group1.value() << 2 | group2.value() >> 4;
    const std::byte byte2 = group2.value() << 4 |
        (!group3.has_value() ? ZERO_BITS_MASK : group3.value() >> 2);
    const std::byte byte3 =
        (!group3.has_value() ? ZERO_BITS_MASK : group3.value() << 6) |
        (!group4.has_value() ? ZERO_BITS_MASK : group4.value());

    std::array<std::byte, 3> array = {byte1, byte2, byte3};
    std::size_t size = !group3.has_value() ? 1 : !group4.has_value() ? 2 : 3;

    return decode_result{array, size, has_padding};
}

std::optional<std::byte> convert_to_byte_holder(const char *c) {
    return convert_to_byte_holder(c, false);
};
std::optional<std::byte> convert_to_byte_holder(const char *c,
                                                bool no_padding) {
    if (no_padding && *c == PADDING) {
        throw std::invalid_argument("invalid padding position. wrong position");
    }

    if (*c == PADDING) {
        return std::nullopt;
    }

    const std::size_t index = ALPHABET.find(*c);
    if (index == std::string::npos) {
        throw std::invalid_argument(std::string("char '") + *c +
                                    "' is not in base64 dictionary");
    }
    return std::optional(std::byte(index));
}
} // namespace

namespace base64 {
std::string encode(const std::vector<std::byte> &source) {
    if (source.empty()) {
        return {};
    }

    const std::span<const std::byte> view{source};
    const std::size_t size{source.size()};
    std::size_t index{0};
    std::string encoded{};

    while (index < size) {
        const std::size_t count = std::min<std::size_t>(3, size - index);
        const std::span<const std::byte> sub = view.subspan(index, count);

        encoded += encode_group(sub);
        index += count;
    }

    return encoded;
}

std::vector<std::byte> decode(const std::string &source) {
    if (source.empty()) {
        return {};
    }

    if (source.size() % 4 != 0) {
        throw std::invalid_argument("source size is not a multiple of four");
    }

    const std::span<const char> view{source};
    std::size_t index{0};
    bool has_padding{false};
    std::vector<std::byte> bytes;
    bytes.reserve(source.size() / 4 * 3);

    while (index < source.size()) {
        if (has_padding) {
            throw std::invalid_argument(
                "invalid padding position. wrong group");
        }

        const std::span<const char> chars = view.subspan(index, 4);
        const decode_result decode_result = decode_group(chars);
        for (std::size_t i{0}; i < decode_result.size; i++) {
            bytes.push_back(decode_result.bytes[i]);
        }
        has_padding = decode_result.has_padding | has_padding;
        index += chars.size();
    }

    return bytes;
}
} // namespace base64