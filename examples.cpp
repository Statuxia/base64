#include "base64.h"
#include <string>
#include <vector>
#include <iostream>
#include <cstddef>

// todo: унести примеры в тесты
void encode_decode_example() {
    std::string message;
    message = "hello world";

    std::vector<std::byte> bytes;
    bytes.reserve(message.size());
    for (char c : message) {
        const unsigned char value = static_cast<unsigned char>(c);
        bytes.push_back(static_cast<std::byte>(value));
    }

    std::string encoded_result = encode(bytes);
    std::vector<std::byte> decoded_result = decode(encoded_result);
    std::string result_message;

    for (std::byte v : decoded_result) {
        const unsigned char value = static_cast<unsigned char>(v);
        result_message.push_back(static_cast<char>(value));
    }

    std::cout << "message: '" << message << "'" << std::endl
              << "encoded result: '" << encoded_result << "'" << std::endl
              << "decoded result: '" << result_message << "'" << std::endl;
}

void decode_broken_string_example() {
    // сценарий с разделителем в последней группе, но не в конце своей группы
    std::string encoded_message = "dGVz=dA=";

    try {
        decode(encoded_message);
    } catch (std::invalid_argument e) {
        std::cout << "encoded message: '" << encoded_message << "'" << std::endl
                  << "exception message: '" << e.what() << "'" << std::endl;
    }

    // сценарий с разделителем не в последней группе, но в конце своей группы
    encoded_message = "dGV=zdA=";

    try {
        decode(encoded_message);
    } catch (std::invalid_argument e) {
        std::cout << "encoded message: '" << encoded_message << "'" << std::endl
                  << "exception message: '" << e.what() << "'" << std::endl;
    }

}

int main() {
    encode_decode_example();
    decode_broken_string_example();
}