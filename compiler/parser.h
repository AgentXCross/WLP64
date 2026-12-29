// Parsing Phase: Sequence of Tokens -> Parse Tree

#include <string>
#include <map>
#include <utility>
#include <optional>
#include <memory>

#include "structs.h"

namespace WLP64::Compiler {

struct SLR1Automaton {
    std::map<std::pair<int, std::string>, int> transitions; // (curr_state, symbol (kind or non-terminal)) -> next_state
    std::map<std::pair<int, std::string>, int> reductions; // (curr_state, lookahead terminal) -> production rule index

    int accept_state;
    int accept_rule;
};

std::optional<int> state_has_valid_reduction(const SLR1Automaton &automaton, int curr_state, const Token &lookahead);

CFG construct_cfg();

SLR1Automaton construct_automaton();

void output_parse_tree(const std::unique_ptr<Node> &node, std::ostream &sink, std::size_t depth = 0);

std::unique_ptr<Node> parser_main(std::vector<Token> &tokenized_program);

}
