// Resolution Phase: 4 cases to consider 
//  1. b <label>, b.cond <label> -> Convert the branch to a relative branch
//  2. .8byte <local_label> -> Create an REL entry
//  3. .8byte <imported_label> -> Replace the value with 0, create an ESR entry
//  4. Create an ESD entry for every exported label
#pragma once

#include <vector>

#include "tokenizer.h"
#include "symbol_table.h"
#include "../shared/armcom.h"

namespace WLP64::Assembler {

struct ResolvedAssembly {
    std::vector<TokenizedLine> lines;
    std::vector<Shared::ARMCOMEntry> footer;
};

ResolvedAssembly resolve(const TokenizedAssembly &assembly, const SymbolTable &symbols);

}
