// Structures used by the Compiler
#pragma once 

#include <memory>
#include <string>
#include <map>
#include <variant>
#include <vector>
#include <optional>
#include <set>
#include <unordered_map>
#include <stdexcept>
#include <utility>

namespace WLP64::Compiler {

enum class Type {
    LONG,
    LONG_STAR,
    NONE
};

struct Rule { // CFG production rule
    std::string lhs;
    std::vector<std::string> rhs;
};

struct Token {
    std::string kind;
    std::string lexeme;
};

struct Node { // Parse tree node 
    std::variant<Rule, Token> data; // Rule implies internal node, Token implies terminal node
    std::vector<std::unique_ptr<Node>> children;
    Type type{Type::NONE};

    Node(std::variant<Rule, Token> data, std::vector<std::unique_ptr<Node>> children, Type type):
        data{std::move(data)}, children{std::move(children)}, type{type} {}

    bool is_leaf_node() const {
        if (std::holds_alternative<Token>(data)) return true;
        return false;
    }

    bool is_internal_node() const {
        return !is_leaf_node();
    }
};

struct CFG {
    std::set<std::string> non_terminals;
    std::vector<Rule> production_rules;
};

struct ProcedureInfo {
    std::vector<Type> param_types;
    std::unordered_map<std::string, Type> symbol_table;
    int declaration_order{0};
};

struct Register {
    std::size_t reg{0};

    explicit Register(std::size_t r): reg{r} {
        if (r > 32) {
            throw std::invalid_argument("Invalid register");
        }
    }

    std::string str() const {
        return "x" + std::to_string(reg);
    }
};

struct Variable {
    Type type{Type::NONE};
    int offset{0}; // offset from x29 (FP)
    std::optional<Register> ref{std::nullopt}; 
};

struct StackFrame {
    std::unordered_map<std::string, Variable> variables{};
    int parameter_count{0};
    int allocated_registers{0};
};

struct CodeGenContext {
    std::unordered_map<std::string, StackFrame> frames{};
    int label_counter{0}; // for label creation
};

}
