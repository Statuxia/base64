#include "base64.h"
#include <cassert>
#include <cstddef>
#include <iostream>
#include <span>
#include <stdexcept>
#include <string>
#include <vector>

namespace {
std::vector<std::byte> to_vector(std::string message) {
    std::vector<std::byte> bytes;
    bytes.reserve(message.size());
    for (char c : message) {
        const unsigned char value = static_cast<unsigned char>(c);
        bytes.push_back(static_cast<std::byte>(value));
    }
    return bytes;
}
} // namespace

static const std::string MESSAGE_0 = "hello world";
static const std::string MESSAGE_1 = "hello world1";
static const std::string MESSAGE_2 = "hello worl";
static const std::string MESSAGE_3 = "test";
static const std::string MESSAGE_0_ENCODED =
    "aGVsbG8gd29ybGQ="; // encoded 'hello world'
static const std::string MESSAGE_1_ENCODED =
    "aGVsbG8gd29ybGQx"; // encoded 'hello world1'
static const std::string MESSAGE_2_ENCODED =
    "aGVsbG8gd29ybA==";                                  // encoded 'hello worl'
static const std::string MESSAGE_3_ENCODED = "dGVzdA=="; // encoded 'test'
static const std::string MESSAGE_3_ENCODED_BROKEN =
    "dGVzd=A="; // broken 'test' with padding in wrong position
static const std::string MESSAGE_3_ENCODED_BROKEN_2 =
    "dGV=zdA="; // broken 'test' with padding in wrong group
static const std::string MESSAGE_3_ENCODED_BROKEN_3 =
    "dGVzdA="; // broken 'test' with non-multiple size
static const std::string MESSAGE_3_ENCODED_BROKEN_4 =
    "dGV@zdA="; // broken 'test' with char not in base64 dictionary
static const std::string MESSAGE_3_ENCODED_BROKEN_5 =
    "dGVzd==="; // broken 'test' with 3 paddings
const std::vector<std::byte> MESSAGE_0_BYTES =
    to_vector(MESSAGE_0); // 'hello world' vector
const std::vector<std::byte> MESSAGE_1_BYTES =
    to_vector(MESSAGE_1); // 'hello world1' vector
const std::vector<std::byte> MESSAGE_2_BYTES =
    to_vector(MESSAGE_2); // 'hello worl' vector
const std::vector<std::byte> MESSAGE_3_BYTES =
    to_vector(MESSAGE_3); // 'test' vector

void encode_empty_string() {
    std::string encoded_result = base64::encode({});

    assert("" == encoded_result);
}

void encode_valid_no_padding() {
    std::string encoded_result =
        base64::encode(std::span<const std::byte>{MESSAGE_1_BYTES});

    assert(MESSAGE_1_ENCODED == encoded_result);
}

void encode_valid_one_padding() {
    std::string encoded_result =
        base64::encode(std::span<const std::byte>{MESSAGE_0_BYTES});

    assert(MESSAGE_0_ENCODED == encoded_result);
}

void encode_valid_two_padding() {
    std::string encoded_result =
        base64::encode(std::span<const std::byte>{MESSAGE_2_BYTES});

    assert(MESSAGE_2_ENCODED == encoded_result);
}

void encode_decode_binary_bytes() {
    const std::vector<std::byte> bytes{
        std::byte{0x00},
        std::byte{0x80},
        std::byte{0xFF},
    };

    const std::string encoded =
        base64::encode(std::span<const std::byte>{bytes});
    const std::vector<std::byte> decoded = base64::decode(encoded);

    assert(bytes == decoded);
}

void decode_empty() {
    std::vector<std::byte> decoded_result = base64::decode({});

    assert(std::vector<std::byte>{} == decoded_result);
}

void decode_wrong_padding_position() {
    bool exception_caught = false;
    try {
        std::vector<std::byte> decoded_result =
            base64::decode(MESSAGE_3_ENCODED_BROKEN);
    } catch (const std::invalid_argument &e) {
        assert("invalid padding position. wrong position" ==
               std::string(e.what()));
        exception_caught = true;
    }
    assert(exception_caught);
}

void decode_non_canonical_base64_string() {
    bool exception_caught = false;
    try {
        std::vector<std::byte> decoded_result =
            base64::decode(MESSAGE_3_ENCODED_BROKEN_2);
    } catch (const std::invalid_argument &e) {
        assert("non-canonical base64 string" == std::string(e.what()));
        exception_caught = true;
    }
    assert(exception_caught);
}

void decode_wrong_size() {
    bool exception_caught = false;
    try {
        std::vector<std::byte> decoded_result =
            base64::decode(MESSAGE_3_ENCODED_BROKEN_3);
    } catch (const std::invalid_argument &e) {
        assert("source size is not a multiple of four" ==
               std::string(e.what()));
        exception_caught = true;
    }
    assert(exception_caught);
}

void decode_char_not_in_dictionary() {
    bool exception_caught = false;
    try {
        std::vector<std::byte> decoded_result =
            base64::decode(MESSAGE_3_ENCODED_BROKEN_4);
    } catch (const std::invalid_argument &e) {
        assert("char '@' is not in base64 dictionary" == std::string(e.what()));
        exception_caught = true;
    }
    assert(exception_caught);
}

void decode_wrong_padding_amount() {
    bool exception_caught = false;
    try {
        std::vector<std::byte> decoded_result =
            base64::decode(MESSAGE_3_ENCODED_BROKEN_5);
    } catch (const std::invalid_argument &e) {
        assert("invalid padding position. wrong position" ==
               std::string(e.what()));
        exception_caught = true;
    }
    assert(exception_caught);
}

void decode_valid() {
    std::vector<std::byte> decoded_result = base64::decode(MESSAGE_3_ENCODED);

    assert(MESSAGE_3_BYTES == decoded_result);
}

int main() {
    std::cout << "encode_empty_string: ";
    encode_empty_string();
    std::cout << "✓" << std::endl;

    std::cout << "encode_valid_no_padding: ";
    encode_valid_no_padding();
    std::cout << "✓" << std::endl;

    std::cout << "encode_valid_one_padding: ";
    encode_valid_one_padding();
    std::cout << "✓" << std::endl;

    std::cout << "encode_valid_two_padding: ";
    encode_valid_two_padding();
    std::cout << "✓" << std::endl;

    std::cout << "encode_decode_binary_bytes: ";
    encode_decode_binary_bytes();
    std::cout << "✓" << std::endl;

    std::cout << "decode_empty: ";
    decode_empty();
    std::cout << "✓" << std::endl;

    std::cout << "decode_wrong_padding_position: ";
    decode_wrong_padding_position();
    std::cout << "✓" << std::endl;

    std::cout << "decode_non_canonical_base64_string: ";
    decode_non_canonical_base64_string();
    std::cout << "✓" << std::endl;

    std::cout << "decode_wrong_size: ";
    decode_wrong_size();
    std::cout << "✓" << std::endl;

    std::cout << "decode_char_not_in_dictionary: ";
    decode_char_not_in_dictionary();
    std::cout << "✓" << std::endl;

    std::cout << "decode_wrong_padding_amount: ";
    decode_wrong_padding_amount();
    std::cout << "✓" << std::endl;

    std::cout << "decode_valid: ";
    decode_valid();
    std::cout << "✓" << std::endl;
}