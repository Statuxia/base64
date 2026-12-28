# base64

Библиотека для кодирования байтовой последовательности в base64-строку. base64 представляет из себя 6-битовую кодировку из 64 символов ascii и предоставляет целостную и надежную передачу данных по строковым каналам коммуникаций.

### Требования:
Текущая реализация использует `<span>`, поэтому минимальная версия: C++20. При необходимости можно уйти от использования span для понижения до C++17

### Использование:

Скачайте `include/base64.h` и `base64.cpp`, после чего положите их рядом с файлом вашей программы.

Подключение библиотеки:

```cpp
#include "base64.h"
```

Кодирование и декодирование строки:

```cpp
const std::string message = "hello";
std::vector<std::byte> bytes;
for (unsigned char c : message) {
    bytes.push_back(static_cast<std::byte>(c));
}

const std::string encoded = encode(bytes); // неявное преобразование в std::span<const std::byte>
std::cout << encoded << std::endl;

const std::vector<std::byte> decoded_bytes = decode(encoded); // неявное преобразование в std::string_view
std::string decoded_message;
for (std::byte b : decoded_bytes) {
    decoded_message.push_back(static_cast<char>(b));
}

std::cout << decoded_message << std::endl;
```

[!] Компиляция программы должна включать `base64.cpp`

### Тесты:

Тестовые сценарии можно запустить через Makefile или вручную

#### Makefile

```sh
make clean && make test
```

#### Ручная сборка и запуск

```sh
g++ -std=c++20 -Wall -Wextra -O0 -g -Iinclude ./tests/base64_test.cpp base64.cpp -o app && ./app
```

Ожидаемым сценарием будет штатное завершение программы без сообщений о неверном утверждении (assertion).
