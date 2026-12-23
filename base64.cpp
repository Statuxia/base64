#include "base64.h"
#include <array>
#include <cstddef>
#include <optional>
#include <stdexcept>
#include <string>
#include <vector>

static const std::string ALPHABET{
    "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/"};
static const char PADDING{'='};
static const std::byte ZERO{0b0};
static const std::byte SHIFT1{0b11};
static const std::byte SHIFT2{0b1111};
static const std::byte SHIFT3{0b111111};

struct encode_bytes {
    const std::byte *byte1;
    const std::byte *byte2;
    const std::byte *byte3;
};
struct decode_chars {
    const char *char1;
    const char *char2;
    const char *char3;
    const char *char4;
};
struct decode_result {
    std::array<std::byte, 3> bytes{};
    std::size_t size;
    bool has_padding;
};

namespace {
std::optional<std::byte> convert_to_byte_holder(const char *c);
std::optional<std::byte> convert_to_byte_holder(const char *c, bool no_padding);

std::string encode_group(const encode_bytes bytes) {
    if (bytes.byte1 == nullptr) {
        throw std::invalid_argument("byte1 is nullptr");
    }

    const std::optional<std::byte> group1 =
        std::optional<std::byte>{*bytes.byte1 >> 2};
    const std::optional<std::byte> group2 = std::optional<std::byte>{
        ((*bytes.byte1 & SHIFT1) << 4) |
        (bytes.byte2 == nullptr ? ZERO : *bytes.byte2 >> 4)};
    const std::optional<std::byte> group3 = bytes.byte2 == nullptr
        ? std::nullopt
        : std::optional<std::byte>{
              ((*bytes.byte2 & SHIFT2) << 2) |
              (bytes.byte3 == nullptr ? ZERO : *bytes.byte3 >> 6)};
    const std::optional<std::byte> group4 = bytes.byte3 == nullptr
        ? std::nullopt
        : std::optional<std::byte>{*bytes.byte3 & SHIFT3};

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

decode_result decode_group(decode_chars chars) {
    std::optional<std::byte> group1 = convert_to_byte_holder(chars.char1, true);
    std::optional<std::byte> group2 = convert_to_byte_holder(chars.char2, true);
    std::optional<std::byte> group3;
    std::optional<std::byte> group4;
    bool has_padding{!group2.has_value()};

    if (*chars.char3 == PADDING) {
        has_padding = true;
        group3 = std::nullopt;
    } else if (has_padding) {
        throw std::invalid_argument("char after padding");
    } else {
        group3 = convert_to_byte_holder(chars.char3);
    }

    if (*chars.char4 == PADDING) {
        has_padding = true;
        group4 = std::nullopt;
    } else if (has_padding) {
        throw std::invalid_argument("char after padding");
    } else {
        group4 = convert_to_byte_holder(chars.char4);
    }

    const std::byte byte1 = group1.value() << 2 | group2.value() >> 4;
    const std::byte byte2 = group2.value() << 4 |
        (!group3.has_value() ? ZERO : group3.value() >> 2);
    const std::byte byte3 = (!group3.has_value() ? ZERO : group3.value() << 6) |
        (!group4.has_value() ? ZERO : group4.value());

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

std::string encode(const std::vector<std::byte> &source) {
    if (source.empty()) {
        return {};
    }

    const std::size_t size{source.size()};
    std::size_t index{0};
    std::string encoded{};

    while (index < size) {
        const encode_bytes bytes{
            &source.at(index),
            index + 1 < size ? &source.at(index + 1) : nullptr,
            index + 2 < size ? &source.at(index + 2) : nullptr};

        encoded += encode_group(bytes);
        index += 3;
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

    std::size_t index{0};
    bool has_padding{false};
    std::vector<std::byte> bytes;
    bytes.reserve(source.size() / 4 * 3);

    while (index < source.size()) {
        if (has_padding) {
            throw std::invalid_argument(
                "invalid padding position. wrong group");
        }

        const decode_chars chars =
            decode_chars{&source[index], &source[index + 1], &source[index + 2],
                         &source[index + 3]};

        const decode_result decode_result = decode_group(chars);
        for (std::size_t i{0}; i < decode_result.size; i++) {
            bytes.push_back(decode_result.bytes[i]);
        }
        has_padding = decode_result.has_padding | has_padding;
        index += 4;
    }

    return bytes;
}
