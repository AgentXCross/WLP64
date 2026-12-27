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

std::unique_ptr<Node> parser_main(const std::vector<Token> &tokenized_program);

}
