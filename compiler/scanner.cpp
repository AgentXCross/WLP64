#include <stdexcept>

#include "scanner.h"

namespace WLP64::Compiler {

bool is_char(const std::string &s) { return s.size() == 1; }
bool is_range(const std::string &s) { return s.size() == 3 && s.at(1) == '-'; }
bool is_whitespace(char c) { return c == ' ' || c == '\t' || c == '\n'; }

bool char_in_vector(char c, const std::vector<char> &vec) {
    for (auto it{vec.begin()}; it != vec.end(); ++it) {
        if (*it == c) return true;
    }

    return false;
}

bool is_state_accepting(const std::string &state_name, const std::vector<DFAState> &states) {
    for (auto it{states.begin()}; it != states.end(); ++it) {
        if (it->state_name == state_name) {
            if (it->accepting) return true;
            else return false;
        }
    }

    return false;
}

std::string state_to_kind(const std::string &accepting_state, const std::string &lexeme) {
    if (accepting_state == "identifier") {
        if (lexeme == "wain") return "WAIN";
        else if (lexeme == "long") return "LONG";
        else if (lexeme == "if") return "IF";
        else if (lexeme == "else") return "ELSE";
        else if (lexeme == "while") return "WHILE";
        else if (lexeme == "println") return "PRINTLN";
        else if (lexeme == "putchar") return "PUTCHAR";
        else if (lexeme == "getchar") return "GETCHAR";
        else if (lexeme == "return") return "RETURN";
        else if (lexeme == "NULL") return "NULL";
        else if (lexeme == "new") return "NEW";
        else if (lexeme == "delete") return "DELETE";
        else return "ID";
    } else if (accepting_state == "zero") {
        return "NUM";
    } else if (accepting_state == "number") {
        return "NUM";
    } else if (accepting_state == "single_char_ops") {
        if (lexeme == "+") return "PLUS";
        else if (lexeme == "-") return "MINUS";
        else if (lexeme == "/") return "SLASH";
        else if (lexeme == "*") return "STAR";
        else if (lexeme == "&") return "AMP";
        else if (lexeme == ",") return "COMMA";
        else if (lexeme == ";") return "SEMI";
        else if (lexeme == "%") return "PCT";
        else throw std::logic_error{"Scanning Error: Invalid accepting state = " + accepting_state + " or lexeme = " + lexeme};
    } else if (accepting_state == "becomes") {
        return "BECOMES";
    } else if (accepting_state == "lt") {
        return "LT";
    } else if (accepting_state == "gt") {
        return "GT";
    } else if (accepting_state == "comparison") {
        if (lexeme == "<=") return "LE";
        else if (lexeme == ">=") return "GE";
        else if (lexeme == "==") return "EQ";
        else if (lexeme == "!=") return "NE";
        else throw std::logic_error{"Scanning Error: Invalid accepting state = " + accepting_state + " or lexeme = " + lexeme};
    } else if (accepting_state == "brackets") {
        if (lexeme == "(") return "LPAREN";
        else if (lexeme == ")") return "RPAREN";
        else if (lexeme == "[") return "LBRACK";
        else if (lexeme == "]") return "RBRACK";
        else if (lexeme == "{") return "LBRACE";
        else if (lexeme == "}") return "RBRACE";
        else throw std::logic_error{"Scanning Error: Invalid accepting state = " + accepting_state + " or lexeme = " + lexeme};
    } else {
        throw std::logic_error{"Scanning Error: Invalid accepting state = " + accepting_state + " or lexeme = " + lexeme};
    }
}

DFAState delta(const DFAState &s, char symbol, const DFA &dfa) {
    DFAState next_state{};

    if (is_whitespace(symbol)) {
        next_state.error = true;
        return next_state;
    }

    if (!char_in_vector(symbol, dfa.alphabet)) {
        throw std::runtime_error{"Scanning Error: Invalid character = " + symbol};
    }

    for (const DFATransition &t : dfa.transitions) {
        if (s.state_name == t.from_state && char_in_vector(symbol, t.symbols)) {
            next_state.state_name = t.to_state;
            next_state.accepting = is_state_accepting(dfa.states, next_state.state_name);
            next_state.error = false;
            return next_state;
        }
    }

    next_state.error = true;
    return next_state;
}

std::vector<Token> smm(const DFA &dfa, const std::string &wlp4_line, const std::string &initial_state) {
    std::vector<Token> tokens{};

    if (wlp4_line.empty()) return tokens;

    const std::size_t k{wlp4_line.size()}; // number of chars in the line

    
}


}

