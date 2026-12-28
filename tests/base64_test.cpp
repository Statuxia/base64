#include "base64.h"
#include "catch_amalgamated.hpp"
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

TEST_CASE("encode_empty_string") {
    std::string encoded_result = base64::encode({});

    REQUIRE("" == encoded_result);
}

TEST_CASE("encode_valid_no_padding") {
    std::string encoded_result =
        base64::encode(std::span<const std::byte>{MESSAGE_1_BYTES});

    REQUIRE(MESSAGE_1_ENCODED == encoded_result);
}

TEST_CASE("encode_valid_one_padding") {
    std::string encoded_result =
        base64::encode(std::span<const std::byte>{MESSAGE_0_BYTES});

    REQUIRE(MESSAGE_0_ENCODED == encoded_result);
}

TEST_CASE("encode_valid_two_padding") {
    std::string encoded_result =
        base64::encode(std::span<const std::byte>{MESSAGE_2_BYTES});

    REQUIRE(MESSAGE_2_ENCODED == encoded_result);
}

TEST_CASE("encode_decode_binary_bytes") {
    const std::vector<std::byte> bytes{
        std::byte{0x00},
        std::byte{0x80},
        std::byte{0xFF},
    };

    const std::string encoded =
        base64::encode(std::span<const std::byte>{bytes});
    const std::vector<std::byte> decoded = base64::decode(encoded);

    REQUIRE(bytes == decoded);
}

TEST_CASE("decode_empty") {
    std::vector<std::byte> decoded_result = base64::decode({});

    REQUIRE(std::vector<std::byte>{} == decoded_result);
}

TEST_CASE("decode_wrong_padding_position") {
    bool exception_caught = false;
    try {
        std::vector<std::byte> decoded_result =
            base64::decode(MESSAGE_3_ENCODED_BROKEN);
    } catch (const std::invalid_argument &e) {
        REQUIRE("invalid padding position. wrong position" ==
               std::string(e.what()));
        exception_caught = true;
    }
    REQUIRE(exception_caught);
}

TEST_CASE("decode_non_canonical_base64_string") {
    bool exception_caught = false;
    try {
        std::vector<std::byte> decoded_result =
            base64::decode(MESSAGE_3_ENCODED_BROKEN_2);
    } catch (const std::invalid_argument &e) {
        REQUIRE("non-canonical base64 string" == std::string(e.what()));
        exception_caught = true;
    }
    REQUIRE(exception_caught);
}

TEST_CASE("decode_wrong_size") {
    bool exception_caught = false;
    try {
        std::vector<std::byte> decoded_result =
            base64::decode(MESSAGE_3_ENCODED_BROKEN_3);
    } catch (const std::invalid_argument &e) {
        REQUIRE("source size is not a multiple of four" ==
               std::string(e.what()));
        exception_caught = true;
    }
    REQUIRE(exception_caught);
}

TEST_CASE("decode_char_not_in_dictionary") {
    bool exception_caught = false;
    try {
        std::vector<std::byte> decoded_result =
            base64::decode(MESSAGE_3_ENCODED_BROKEN_4);
    } catch (const std::invalid_argument &e) {
        REQUIRE("char '@' is not in base64 dictionary" == std::string(e.what()));
        exception_caught = true;
    }
    REQUIRE(exception_caught);
}

TEST_CASE("decode_wrong_padding_amount") {
    bool exception_caught = false;
    try {
        std::vector<std::byte> decoded_result =
            base64::decode(MESSAGE_3_ENCODED_BROKEN_5);
    } catch (const std::invalid_argument &e) {
        REQUIRE("invalid padding position. wrong position" ==
               std::string(e.what()));
        exception_caught = true;
    }
    REQUIRE(exception_caught);
}

TEST_CASE("decode_valid") {
    std::vector<std::byte> decoded_result = base64::decode(MESSAGE_3_ENCODED);

    REQUIRE(MESSAGE_3_BYTES == decoded_result);
}