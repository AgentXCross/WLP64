CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Wpedantic -O2

OS = $(shell uname -s)
ARCH = $(shell uname -m)

ifeq ($(OS),Darwin)
    PLATFORM = macos
else ifeq ($(OS),Linux)
    PLATFORM = linux
else
    $(error Unsupported operating system)
endif

ifeq ($(ARCH),aarch64)
    ARCH = arm64
endif

COMPILER_DIR = compiler
COMPILER_LIB = $(COMPILER_DIR)/lib/$(PLATFORM)-$(ARCH)/libwlp64compiler.a
COMPILER_TARGET = wlp64-compiler

.PHONY: compiler clean

compiler: $(COMPILER_TARGET)

$(COMPILER_TARGET): $(COMPILER_DIR)/main.cpp $(COMPILER_LIB)
	$(CXX) $(CXXFLAGS) $(COMPILER_DIR)/main.cpp $(COMPILER_LIB) -o $(COMPILER_TARGET)

clean:
	rm -f $(COMPILER_TARGET)
