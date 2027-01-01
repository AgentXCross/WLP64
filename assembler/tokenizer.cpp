#include <sstream>

#include "tokenizer.h"
#include "arm64_dfa.h"

namespace WLP64::Assembler {

DFA construct_dfa() {
    std::vector<char> alphabet{};

    std::istringstream iss{ASSEMBLY_DFA};
    std::string line{};

    std::getline(iss, line); // Skip .ALPHABET
}

}