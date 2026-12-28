CXX ?= g++
CXXFLAGS ?= -Wall -Wextra -Iinclude -std=c++20
BUILD_PATH ?= ./.build
APP_NAME ?= base64_tests

.PHONY: all test clean

all: $(BUILD_PATH)/$(APP_NAME)

$(BUILD_PATH)/$(APP_NAME): ./tests/base64_test.cpp ./base64.cpp
	mkdir -p $(BUILD_PATH)
	$(CXX) $(CXXFLAGS) $^ -o $@

test: $(BUILD_PATH)/$(APP_NAME)
	$(BUILD_PATH)/$(APP_NAME)

clean:
	rm -rf $(BUILD_PATH)