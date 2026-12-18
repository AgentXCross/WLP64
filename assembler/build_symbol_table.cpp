#include "assembler.hpp"


std::map<std::string, std::uint64_t> ARM64Assembler::build_symbol_table(
    const std::vector<std::vector<Token>> &lines
) {
    std::uint64_t current_address{0};
    std::uint64_t instruction_increment{4}; // number of bytes per instruction

    
}