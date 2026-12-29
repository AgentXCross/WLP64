// Symbol Table Construction: Maps each local label to the address where it is declared
#pragma once

#include <cstdint>
#include <string>
#include <unordered_map>

#include "tokenizer.h"

namespace WLP64::Assembler {

using SymbolTable = std::unordered_map<std::string, std::uint64_t>;

SymbolTable build_symbol_table(const TokenizedAssembly &assembly);

}
