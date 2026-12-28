CXX ?= g++
CXXFLAGS ?= -Wall -Wextra -Iinclude -std=c++20
BUILD_PATH ?= ./.build
APP_NAME ?= base64_tests

CATCH_VERSION := 3.16.1
CATCH_DIR := ./.deps/Catch2-$(CATCH_VERSION)
CATCH_HPP := $(CATCH_DIR)/catch_amalgamated.hpp
CATCH_CPP := $(CATCH_DIR)/catch_amalgamated.cpp
CATCH_BASE_URL := https://raw.githubusercontent.com/catchorg/Catch2/v$(CATCH_VERSION)/extras

.PHONY: all test clean

all: $(BUILD_PATH)/$(APP_NAME)

$(CATCH_HPP):
	mkdir -p $(CATCH_DIR)
	curl -fsSL $(CATCH_BASE_URL)/catch_amalgamated.hpp -o $@

$(CATCH_CPP): $(CATCH_HPP)
	curl -fsSL $(CATCH_BASE_URL)/catch_amalgamated.cpp -o $@

$(BUILD_PATH)/$(APP_NAME): tests/base64_test.cpp base64.cpp include/base64.h $(CATCH_HPP) $(CATCH_CPP)
	mkdir -p $(BUILD_PATH)
	$(CXX) $(CXXFLAGS) -I$(CATCH_DIR) \
		tests/base64_test.cpp base64.cpp $(CATCH_CPP) \
		-o $@

test: $(BUILD_PATH)/$(APP_NAME)
	$(BUILD_PATH)/$(APP_NAME)

clean:
	rm -rf $(BUILD_PATH)