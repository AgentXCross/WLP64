// Tokenizing Phase: Take the preprocessed assembly and convert lines into a sequence of tokens using SMM
#pragma once 

#include <string>
#include <vector>
#include <cstddef>
#include <unordered_set>

namespace WLP64::Assembler {

enum class TokenType {
    NONE,
    DOTID,
    LABEL,
    ID,
    HEXINT,
    REG,
    ZREG,
    SP,
    INT,
    COMMA,
    LBRACK,
    RBRACK,
    NEWLINE
};

struct Token {
    TokenType king;
    std::string lexeme;
};

struct DFAState {
    std::string state_name;
    bool accepting{false};
    bool error{false};
};

struct DFATransition {
    std::string from_state;
    std::vector<char> symbols;
    std::string to_state;
};

struct DFA {
    std::vector<char> alphabet;
    std::vector<DFAState> states;
    std::vector<DFATransition> transitions;
    std::string initial_state;
};

struct TokenizedLine {
    std::vector<Token> tokens;
    std::size_t line_number;
};

struct TokenizedAssembly {
    std::vector<TokenizedLine> lines;
    std::unordered_set<std::string> imports;
    std::unordered_set<std::string> exports;
};

DFA construct_dfa();

}
