#include <stdexcept>
#include <sstream>
#include <iterator>

#include "scanner.h"
#include "wlp4dfa.h"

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
        throw std::runtime_error{std::string{"Scanning Error: Invalid character = "} + symbol};
    }

    for (const DFATransition &t : dfa.transitions) {
        if (s.state_name == t.from_state && char_in_vector(symbol, t.symbols)) {
            next_state.state_name = t.to_state;
            next_state.accepting = is_state_accepting(next_state.state_name, dfa.states);
            next_state.error = false;
            return next_state;
        }
    }

    next_state.error = true;
    return next_state;
}

std::vector<Token> smm(const DFA &dfa, int line_num, std::string &wlp4_line) {
    std::vector<Token> tokens{};

    // strip the comment
    std::size_t comment_pos{wlp4_line.find("//")};
    wlp4_line = wlp4_line.substr(0, comment_pos);

    if (wlp4_line.empty()) return tokens;

    const std::size_t k{wlp4_line.size()}; // number of chars in the line
    DFAState curr_state{dfa.initial_state, false, false};
    std::string lexeme{};

    for (std::size_t i{0}; i <= k; ) {

        // skip leading whitespaces
        if (i < k && curr_state.state_name == dfa.initial_state && is_whitespace(wlp4_line.at(i))) {
            ++i;
            if (i == k) return tokens;
            continue;
        }

        // determine the next state
        DFAState next_state{};

        if (i < k) next_state = delta(curr_state, wlp4_line.at(i), dfa);
        else next_state.error = true;

        if (next_state.error) {
            if (!curr_state.accepting) throw std::runtime_error{"Scanning Error: Invalid token on line " + std::to_string(line_num) + " -> " + lexeme};

            std::string kind{state_to_kind(curr_state.state_name, lexeme)};

            if (kind == "NUM") {
                try {
                    std::stoll(lexeme);
                } catch (...) {
                    throw std::out_of_range("Scanning Error: Integer out of range on line " + std::to_string(line_num) + " -> " + lexeme);
                }
            }

            tokens.push_back(Token{kind, lexeme});

            curr_state.state_name = dfa.initial_state;
            curr_state.error = false;
            curr_state.accepting = false;

            lexeme.clear();

            if (i == k) return tokens;
        } else {
            curr_state = next_state;
            lexeme += wlp4_line.at(i);
            ++i;
        }
    }

    throw std::logic_error("Compiler Error in smm()");
}

DFA construct_dfa() {
    std::istringstream iss{WLP4_DFA};
    std::string s{};

    std::vector<char> alphabet{};
    std::vector<DFAState> states{};
    std::vector<DFATransition> transitions{};
    std::string initial_state{};

    std::getline(iss, s); // Skip .ALPHABET

    while (iss >> s) {
        if (s == ".STATES") break;

        if (is_range(s)) {
            for (char c{s.at(0)}; c <= s.at(2); ++c) {
                alphabet.push_back(c);
            }
        } else if (is_char(s)) {
            alphabet.push_back(s.at(0));
        }
    }

    // .STATES Section
    bool initial{true};
    while (iss >> s) {
        if (s == ".TRANSITIONS") break;

        bool accepting{false};
        if (s.size() > 0 && s.back() == '!') {
            accepting = true;
            s.pop_back();
        }

        if (initial) { 
            initial_state = s;
            states.push_back(DFAState{s, accepting, false});
            initial = false;
        } else states.push_back(DFAState{s, accepting, false});
    }

    std::getline(iss, s); // consume the extra newline

    // .TRANSITIONS Section
    while (std::getline(iss, s)) {
        if (s == ".INPUT") break;

        std::string from_state, to_state;
        std::vector<char> symbols{};

        std::istringstream line{s};
        std::vector<std::string> line_vec{};

        while (line >> s) line_vec.push_back(s);

        from_state = line_vec.front();
        to_state = line_vec.back();

        for (std::size_t i{1}; i < line_vec.size() - 1; ++i) {
            s = line_vec.at(i);

            if (is_char(s)) symbols.push_back(s.at(0));
            else if (is_range(s)) {
                for (char c{s.at(0)}; c <= s.at(2); ++c) {
                    symbols.push_back(c);
                }
            }
        }

        transitions.push_back(DFATransition{from_state, symbols, to_state});
    }

    return DFA{alphabet, initial_state, states, transitions};
}

void output_tokens(const std::vector<Token> &tokenized_program, std::ostream &sink) {
    for (auto it{tokenized_program.begin()}; it != tokenized_program.end(); ++it) {
        sink << it->kind << " " << it->lexeme << "\n";
    }
}

std::vector<Token> scanner_main(std::istream &source) {
    std::vector<Token> tokenized_program{};
    std::string source_code_line{};

    DFA dfa{construct_dfa()};

    int line_num{1};

    while (std::getline(source, source_code_line)) {
        std::vector<Token> tokenized_line{smm(dfa, line_num, source_code_line)};

        tokenized_program.insert(
            tokenized_program.end(),
            std::make_move_iterator(tokenized_line.begin()),
            std::make_move_iterator(tokenized_line.end())
        );

        ++line_num;
    }

    return tokenized_program;
}

}
