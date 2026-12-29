// Scanning Phase: Source Code -> Sequence of Tokens using Simplified Maximal Munch
#pragma once

#include <string>
#include <vector>
#include <iostream>

#include "structs.h"

namespace WLP64::Compiler {

struct DFAState {
    std::string state_name;
    bool accepting{false}; // In accepting state
    bool error{false}; // In error state
};

struct DFATransition {
    std::string from_state;
    std::vector<char> symbols;
    std::string to_state;
};

struct DFA {
    std::vector<char> alphabet;
    std::string initial_state;
    std::vector<DFAState> states;
    std::vector<DFATransition> transitions;
};

bool is_char(const std::string &s); // string length 1
bool is_range(const std::string &s); // ex: a-z, e-m
bool is_whitespace(char c); // whitespace, tab, line feed
bool char_in_vector(char c, const std::vector<char> &vec);
bool is_state_accepting(const std::string &state_name, const std::vector<DFAState> &states);

// From DFA accepting state to token kind
std::string state_to_kind(const std::string &accepting_state, const std::string &lexeme);

// Returns the next state given the current state
// Handles whitespaces -> immediately declares an error
DFAState delta(const DFAState &s, char symbol, const DFA &dfa);

// Runs Simplified Maximal Munch on a line of WLP4 line of code
// Returns a vector of tokens
// Handles comments (//) and leading whitespaces
std::vector<Token> smm(const DFA &dfa, int line_num, std::string &wlp4_line);

// Constructs the DFA using the DFA definition from wlp4dfa.h
DFA construct_dfa();

void output_tokens(const std::vector<Token> &tokenized_program, std::ostream &sink);

// main function, converts WLP4 source code from a source to sequence of tokens
std::vector<Token> scanner_main(std::istream &source);

}
