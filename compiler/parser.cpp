#include <deque>
#include <sstream>
#include <set>
#include <iostream>
#include <string>

#include "parser.h"
#include "cfg.h"

namespace WLP64::Compiler {

std::optional<int> state_has_valid_reduction(const SLR1Automaton &automaton, int curr_state, const Token &lookahead) {
    auto it{automaton.reductions.find({curr_state, lookahead.kind})};

    if (it == automaton.reductions.end()) return std::nullopt;
    else return it->second;
}

CFG construct_cfg() {
    std::istringstream iss{WLP4_CFG};
    std::string cfg_line{};

    std::string s{};

    std::set<std::string> non_terminals{};
    std::vector<Rule> production_rules{};

    std::getline(iss, cfg_line); // skip the .CFG header

    while (std::getline(iss, cfg_line)) {
        std::istringstream cfg_line_iss{cfg_line};

        std::string lhs{};
        std::vector<std::string> rhs{};

        cfg_line_iss >> lhs;
        non_terminals.insert(lhs);

        while (cfg_line_iss >> s) rhs.push_back(s);

        production_rules.push_back(Rule{lhs, rhs});
    }

    return CFG{non_terminals, production_rules};
}

SLR1Automaton construct_automaton() {
    std::istringstream transitions_iss{WLP4_TRANSITIONS};
    std::istringstream reductions_iss{WLP4_REDUCTIONS};

    std::string line{};

    std::getline(transitions_iss, line); // Skip .TRANSITIONS
    std::getline(reductions_iss, line);  // Skip .REDUCTIONS

    std::map<std::pair<int, std::string>, int> transitions;
    std::map<std::pair<int, std::string>, int> reductions;

    int accept_state, accept_rule;

    while (std::getline(transitions_iss, line)) {
        std::istringstream iss{line};

        int from_state, to_state;
        std::string transition_symbol{};

        iss >> from_state >> transition_symbol >> to_state;

        transitions[{from_state, transition_symbol}] = to_state;
    }

    while (std::getline(reductions_iss, line)) {
        std::istringstream iss{line};

        int state, rule_num;
        std::string lookahead{};

        iss >> state >> rule_num >> lookahead;

        if (lookahead == ".ACCEPT") {
            accept_rule = rule_num;
            accept_state = state;
        }

        reductions[{state, lookahead}] = rule_num;
    }

    return SLR1Automaton{transitions, reductions, accept_state, accept_rule};
}

void output_parse_tree(const std::unique_ptr<Node> &node, std::ostream &sink, std::size_t depth) {
    sink << std::string(depth, '\t');

    if (node->is_leaf_node()) {
        const Token &token{std::get<Token>(node->data)};
        sink << token.kind << " " << token.lexeme << '\n';
    } else {
        const Rule &rule{std::get<Rule>(node->data)};

        sink << rule.lhs;
        for (const std::string &symbol : rule.rhs) {
            sink << " " << symbol;
        }
        sink << '\n';

        for (const auto &child : node->children) {
            output_parse_tree(child, sink, depth + 1);
        }
    }
}

std::unique_ptr<Node> parser_main(std::vector<Token> &tokenized_program) {
    CFG cfg{construct_cfg()};
    SLR1Automaton automaton{construct_automaton()};

    tokenized_program.insert(tokenized_program.begin(), Token{"BOF", "BOF"});
    tokenized_program.push_back(Token{"EOF", "EOF"});

    std::deque<Token> input{tokenized_program.begin(), tokenized_program.end()}; // tokens not yet consumed
    std::deque<int> state_stack{0};
    std::deque<std::unique_ptr<Node>> symbol_stack{}; // stores partially constructed parse trees until the end where it is only the root node

    int terminals_shifted{0};

    while (true) {
        if (state_stack.empty()) throw std::logic_error{"Parser Error: State stack is empty"};

        // Base Case
        if (input.empty() && state_stack.back() == automaton.accept_state) {
            const Rule &rule{cfg.production_rules.at(automaton.accept_rule)};

            auto new_root{std::make_unique<Node>(rule, std::vector<std::unique_ptr<Node>>{}, Type::NONE)};
            new_root->children.resize(rule.rhs.size());

            for (std::size_t i{rule.rhs.size()}; i > 0; --i) {
                new_root->children.at(i - 1) = std::move(symbol_stack.back());
                symbol_stack.pop_back();
                state_stack.pop_back();
            }

            return new_root;
        }

        if (input.empty()) {
            throw std::logic_error("Parser Error: Parsing did not end with state stack of size 1 in accepting state");
        }

        auto reducing_rule{state_has_valid_reduction(automaton, state_stack.back(), input.front())};
        if (reducing_rule) { // reduce, pop from both stacks and make a new node parent
            const Rule &rule{cfg.production_rules.at(*reducing_rule)};

            std::size_t rhs_size{rule.rhs == std::vector<std::string>{".EMPTY"} ? 0 : rule.rhs.size()};

            auto new_parent{std::make_unique<Node>(rule, std::vector<std::unique_ptr<Node>>{}, Type::NONE)};
            new_parent->children.resize(rhs_size);

            for (std::size_t i{rhs_size}; i > 0; --i) {
                new_parent->children.at(i - 1) = std::move(symbol_stack.back());
                symbol_stack.pop_back();
                state_stack.pop_back();
            }

            int curr_state{state_stack.back()};
            int next_state{automaton.transitions.at({curr_state, rule.lhs})};

            symbol_stack.push_back(std::move(new_parent));
            state_stack.push_back(next_state);
        } else { // shift a terminal, push to both stacks, move state
            Token shift_token{input.front()};

            auto it{automaton.transitions.find({state_stack.back(), shift_token.kind})};

            if (it == automaton.transitions.end()) {
                throw std::runtime_error{
                    "Parser Error: Invalid syntax at token " + std::to_string(terminals_shifted + 1) + " [" + 
                    shift_token.kind + ", " + shift_token.lexeme + "]"
                };
            }

            // valid shift
            auto leaf{std::make_unique<Node>(shift_token, std::vector<std::unique_ptr<Node>>{}, Type::NONE)};

            symbol_stack.push_back(std::move(leaf));
            state_stack.push_back(it->second);

            input.pop_front();

            if (shift_token.kind != "BOF" && shift_token.kind != "EOF") {
                ++terminals_shifted;
            }
        }
    }
}

}
