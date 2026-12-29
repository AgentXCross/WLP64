CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Wpedantic -O2

ASSEMBLER_DIR = assembler 
COMPILER_DIR = compiler
LOADER_DIR = loader 
LINKER_DIR = linker 
EMULATOR_DIR = emulator 

COMPILER_SOURCES = \
	$(COMPILER_DIR)/main.cpp \
	$(COMPILER_DIR)/compiler.cpp \
	$(COMPILER_DIR)/scanner.cpp \
	$(COMPILER_DIR)/parser.cpp \
	$(COMPILER_DIR)/semantic.cpp \
	$(COMPILER_DIR)/codegen.cpp \
	$(COMPILER_DIR)/utils.cpp

COMPILER_TARGET = wlp4-compiler

.PHONY: all clean

compiler: $(COMPILER_TARGET)

$(COMPILER_TARGET): $(COMPILER_SOURCES)
	$(CXX) $(CXXFLAGS) $(COMPILER_SOURCES) -o $(COMPILER_TARGET)

clean:
	rm -f $(COMPILER_TARGET)
