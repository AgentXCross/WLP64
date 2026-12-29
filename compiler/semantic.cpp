#include <variant>
#include <vector>
#include <iostream>

#include "semantic.h"
#include "rules.h"

namespace WLP64::Compiler {

namespace TypeChecking{
    Type check_addition(Type left, Type right) {
        if (left == Type::LONG && right == Type::LONG) return Type::LONG;

        if ((left == Type::LONG_STAR && right == Type::LONG) ||
            (left == Type::LONG && right == Type::LONG_STAR))
        { return Type::LONG_STAR; }

        return Type::NONE;
    } 

    Type check_subtraction(Type left, Type right) {
        if (left == right && left != Type::NONE) return Type::LONG;
        if (left == Type::LONG_STAR && right == Type::LONG) return Type::LONG_STAR;
        return Type::NONE;
    }

    Type check_mul_div_mod(Type left, Type right) {
        if (left == Type::LONG && right == Type::LONG) return Type::LONG;
        return Type::NONE;
    }

    Type check_deref(Type t) {
        if (t == Type::LONG_STAR) return Type::LONG;
        return Type::NONE;
    }

    Type check_addressof(Type t) {
        if (t == Type::LONG) return Type::LONG_STAR;
        return Type::NONE;
    }

    Type check_new(Type t) {
        if (t == Type::LONG) return Type::LONG_STAR;
        return Type::NONE;
    }
}

std::vector<Type> collect_arg_types(const Node &arglist_node) {
    std::vector<Type> arg_types{};

    const Node *curr{&arglist_node};

    while (true) {
        arg_types.push_back(curr->children[0]->type);

        if (std::get<Rule>(curr->data) == arglist_expr) break;

        curr = curr->children.at(2).get();
    }

    return arg_types;
}

void add_parameter(const Node &dcl_node, ProcedureInfo &info) {
    std::string param_name{std::get<Token>(dcl_node.children[1]->data).lexeme};

    if (info.symbol_table.find(param_name) != info.symbol_table.end()) {
        throw std::runtime_error{"Semantic Error: Two instances of identifier \"" + param_name + "\" in parameter list"};
    }

    Type param_type{std::get<Rule>(dcl_node.children[0]->data) == type_long ? Type::LONG : Type::LONG_STAR};

    info.symbol_table[param_name] = param_type;
    info.param_types.push_back(param_type);
}

void build_symbol_table(const Node &node, ProcedureInfo &info) {
    if (node.is_leaf_node()) return; // base case: leaf node

    const Rule &rule{std::get<Rule>(node.data)};

    // Handle parameters
    if (rule == main_rule) {
        add_parameter(*node.children[wain_first_param_idx], info);
        add_parameter(*node.children[wain_second_param_idx], info);

    } else if (rule == procedure_rule) {
        const Node *params_node{node.children[procedure_params_idx].get()};

        if (std::get<Rule>(params_node->data).rhs.at(0) != ".EMPTY") {
            const Node *paramlist_node{params_node->children[0].get()};

            while (std::get<Rule>(paramlist_node->data) == paramlist_comma) {
                add_parameter(*paramlist_node->children[0], info);
                paramlist_node = paramlist_node->children[2].get();
            }

            add_parameter(*paramlist_node->children[0], info);
        }
    }

    // Recurse
    for (const auto &child : node.children) {
        build_symbol_table(*child, info);
    }

    // Handle local variable declarations
    if (rule == dcls_rule_null || rule == dcls_rule_num) {
        const Node &dcl_node{*node.children[dcl_node_idx]};

        std::string var_name{std::get<Token>(dcl_node.children[1]->data).lexeme};
        Type var_type{std::get<Rule>(dcl_node.children[0]->data) == type_long ? Type::LONG : Type::LONG_STAR};

        if (info.symbol_table.find(var_name) != info.symbol_table.end()) {
            throw std::runtime_error{"Semantic Error: Two instances of identifer \"" + var_name + "\""};
        }

        if (rule == dcls_rule_num && var_type != Type::LONG) {
            throw std::runtime_error{"Semantic Error: Invalid NUM initializer type"};
        }

        if (rule == dcls_rule_null && var_type != Type::LONG_STAR) {
            throw std::runtime_error{"Semantic Error: Invalid NULL initializer type"};
        }

        info.symbol_table[var_name] = var_type;
    }
}

void build_hierarchical_symbol_table(const Node &node, ProcedureTable &hierarchical_symbol_table, int &declaration_order) {
    if (node.is_leaf_node()) return;

    const Rule &rule{std::get<Rule>(node.data)};

    if (rule.rhs[0] == ".EMPTY") return; 

    if (rule == procedure_rule) {
        std::string procedure_name{std::get<Token>(node.children[procedure_name_idx]->data).lexeme};

        if (hierarchical_symbol_table.find(procedure_name) != hierarchical_symbol_table.end()) {
            throw std::runtime_error{"Semantic Error: Two instances of function \"" + procedure_name + "\""};
        }

        build_symbol_table(node, hierarchical_symbol_table[procedure_name]);
        hierarchical_symbol_table[procedure_name].declaration_order = declaration_order;
        ++declaration_order;

        return;
    } else if (rule == main_rule) {
        if (hierarchical_symbol_table.find("wain") != hierarchical_symbol_table.end()) {
            throw std::runtime_error{"Semantic Error: Two instances of the wain function"};
        }

        build_symbol_table(node, hierarchical_symbol_table["wain"]);
        hierarchical_symbol_table["wain"].declaration_order = declaration_order;
        ++declaration_order;

        return;
    }

    for (const auto &child : node.children) {
        build_hierarchical_symbol_table(*child, hierarchical_symbol_table, declaration_order);
    }
}

void annotate_and_validate_types(
    Node &node, 
    const std::string &curr_procedure_name, 
    const std::unordered_map<std::string, Type> &curr_symbol_table, 
    const ProcedureTable &hierarchical_symbol_table
) {
    if (node.is_leaf_node()) { 
        if (std::get<Token>(node.data).kind == "NUM") {
            node.type = Type::LONG;
        } else if (std::get<Token>(node.data).kind == "NULL") {
            node.type = Type::LONG_STAR;
        }

        return;
    }

    const Rule &rule{std::get<Rule>(node.data)};

    if (rule.rhs[0] == ".EMPTY") return;

    if (rule == dcl_rule) {
        Node &id_node{*node.children[1].get()};
        Node &type_node{*node.children[0].get()};

        if (std::get<Rule>(type_node.data) == type_long) {
            id_node.type = Type::LONG;
        } else if (std::get<Rule>(type_node.data) == type_long_star) {
            id_node.type = Type::LONG_STAR;
        }

        return;
    }

    for (const auto &child : node.children) {
        annotate_and_validate_types(*child, curr_procedure_name, curr_symbol_table, hierarchical_symbol_table);
    }

    // propagate the types up the tree after recursing
    if (rule == expr_term || rule == term_factor) { // pass down rules
        node.type = node.children[0]->type;
    } else if (rule.lhs == "factor") { 
        if (rule == factor_num || rule == factor_null) {
            node.type = node.children[0]->type;
        } else if (rule == factor_paren) {
            node.type = node.children[1]->type;
        } else if (rule == factor_id) {
            std::string id{std::get<Token>(node.children[0]->data).lexeme};

            if (curr_symbol_table.find(id) == curr_symbol_table.end()) {
                throw std::runtime_error{"Semantic Error: Use of an undeclared variable \"" + id + "\" in " + curr_procedure_name};
            }

            node.children[0]->type = curr_symbol_table.at(id);
            node.type = curr_symbol_table.at(id);
        } else if (rule == factor_amp) {
            Type result_type{TypeChecking::check_addressof(node.children[1]->type)};
            if (result_type == Type::NONE) throw std::runtime_error{"Semantic Error: Invalid operand types for & in " + curr_procedure_name};

            node.type = result_type;
        } else if (rule == factor_star) {
            Type result_type{TypeChecking::check_deref(node.children[1]->type)};
            if (result_type == Type::NONE) throw std::runtime_error{"Semantic Error: Invalid operand types for * (deref) in " + curr_procedure_name};

            node.type = result_type;
        } else if (rule == factor_new) {
            Type result_type{TypeChecking::check_new(node.children[3]->type)};
            if (result_type == Type::NONE) throw std::runtime_error{"Semantic Error: Invalid operator types for new in " + curr_procedure_name};

            node.type = result_type;
        } else if (rule == factor_call_noargs) {
            std::string id{std::get<Token>(node.children[0]->data).lexeme};

            if (curr_symbol_table.find(id) != curr_symbol_table.end()) throw std::runtime_error{"Semantic Error: Local variable \"" + id + "\" name clash with function call in" + curr_procedure_name};
            if (hierarchical_symbol_table.find(id) == hierarchical_symbol_table.end()) throw std::runtime_error{"Semantic Error: No declaration for function \"" + id + "\" in " + curr_procedure_name};
            if (!hierarchical_symbol_table.at(id).param_types.empty()) throw std::runtime_error{"Semantic Error: Function \"" + id + "\" expects arguments in " + curr_procedure_name};

            if (hierarchical_symbol_table.at(curr_procedure_name).declaration_order <
                hierarchical_symbol_table.at(id).declaration_order
            ) { 
                throw std::runtime_error{"Semantic Error: Function \"" + id + "\" called before declaration"}; 
            }

            node.type = Type::LONG; 

        } else if (rule == factor_call_args) {
            std::string id{std::get<Token>(node.children[0]->data).lexeme};

            if (curr_symbol_table.find(id) != curr_symbol_table.end()) throw std::runtime_error{"Semantic Error: Local variable \"" + id + "\" name clash with function call in " + curr_procedure_name};
            if (hierarchical_symbol_table.find(id) == hierarchical_symbol_table.end()) throw std::runtime_error{"Semantic Error: No declaration for function \"" + id + "\" in " + curr_procedure_name};

            if (hierarchical_symbol_table.at(curr_procedure_name).declaration_order <
                hierarchical_symbol_table.at(id).declaration_order
            ) {
                throw std::runtime_error{"Semantic Error: Function \"" + id + "\" called before declaration"};
            }

            std::vector<Type> arg_types{collect_arg_types(*node.children[2])};

            if (arg_types != hierarchical_symbol_table.at(id).param_types) throw std::runtime_error{"Semantic Error: Wrong argument types for \"" + id + "\" call in " + curr_procedure_name};

            node.type = Type::LONG;

        } else if (rule == factor_getchar) {
            node.type = Type::LONG;
        }
    } else if (rule.lhs == "term") {
        if (rule == term_star || rule == term_slash || rule == term_pct) {
            Type result_type{TypeChecking::check_mul_div_mod(node.children[0]->type, node.children[2]->type)};

            char operand{};

            if (rule == term_star) operand = '*';
            else if (rule == term_slash) operand = '/';
            else if (rule == term_pct) operand = '%';

            if (result_type == Type::NONE) throw std::runtime_error{"Semantic Error: Invalid operand types for " + std::string{operand} + " in " + curr_procedure_name};

            node.type = result_type;
        }
    } else if (rule.lhs == "expr") {
        if (rule == expr_plus) {
            Type result_type{TypeChecking::check_addition(node.children[0]->type, node.children[2]->type)};
            if (result_type == Type::NONE) throw std::runtime_error{"Semantic Error: Invalid operand types for + in " + curr_procedure_name};

            node.type = result_type;
        } else if (rule == expr_minus) {
            Type result_type{TypeChecking::check_subtraction(node.children[0]->type, node.children[2]->type)};
            if (result_type == Type::NONE) throw std::runtime_error{"Semantic Error: Invalid operand types for - in " + curr_procedure_name};

            node.type = result_type;
        }
    } else if (rule.lhs == "lvalue") {
        if (rule == lvalue_id) {
            std::string id{std::get<Token>(node.children[0]->data).lexeme};

            if (curr_symbol_table.find(id) == curr_symbol_table.end()) throw std::runtime_error{"Semantic Error: No declaration for variable \"" + id + "\" in " + curr_procedure_name};

            node.children[0]->type = curr_symbol_table.at(id);
            node.type = curr_symbol_table.at(id);

        } else if (rule == lvalue_paren) {
            node.type = node.children[1]->type;

        } else if (rule == lvalue_star) {
            Type result_type{TypeChecking::check_deref(node.children[1]->type)};
            if (result_type == Type::NONE) throw std::runtime_error{"Semantic Error: Invalid operand types for * (deref) in " + curr_procedure_name};

            node.type = result_type;
        }
    } else if (rule.lhs == "statement") {
        if (rule == statement_assign) {
            if (node.children[0]->type != node.children[2]->type) {
                throw std::runtime_error{"Semantic Error: Both sides of = must have the same type in " + curr_procedure_name};
            }
        } else if (rule == statement_println) {
            if (node.children[2]->type != Type::LONG) {
                throw std::runtime_error("Semantic Error: println in " + curr_procedure_name + " expects long");
            }
        } else if (rule == statement_putchar) {
            if (node.children[2]->type != Type::LONG) {
                throw std::runtime_error("Semantic Error: putchar in " + curr_procedure_name + " expects long");
            }
        } else if (rule == statement_delete) {
            if (node.children[3]->type != Type::LONG_STAR) {
                throw std::runtime_error("Semantic Error: delete in " + curr_procedure_name + " expects long*");
            }
        }
    } else if (rule.lhs == "test") {
        if (node.children[0]->type != node.children[2]->type) {
            throw std::runtime_error{"Semantic Error: Test operands must have the same type in " + curr_procedure_name};
        }
    }
}

void annotate_and_validate_all(Node &node,const ProcedureTable &hierarchical_symbol_table) {
    if (node.is_leaf_node()) return;

    const Rule &rule{std::get<Rule>(node.data)};

    if (rule == main_rule || rule == procedure_rule) {
        std::string procedure_name{};

        if (rule == main_rule) procedure_name = "wain";
        else procedure_name = std::get<Token>(node.children[procedure_name_idx]->data).lexeme;

        annotate_and_validate_types(
            node,
            procedure_name,
            hierarchical_symbol_table.at(procedure_name).symbol_table,
            hierarchical_symbol_table
        );
    }

    for (const auto &child : node.children) {
        annotate_and_validate_all(*child, hierarchical_symbol_table);
    }
}

void check_main(const Node &main) {
    const auto &dcl_1{*main.children[wain_first_param_idx]};
    const auto &dcl_2{*main.children[wain_second_param_idx]};

    if (main.children[return_expr_idx]->type != Type::LONG) { 
        throw std::runtime_error{"Semantic Error: wain must return long"};
    }

    if (std::get<Token>(dcl_1.children[1]->data).lexeme == std::get<Token>(dcl_2.children[1]->data).lexeme) { 
        throw std::runtime_error{"Semantic Error: wain parameters cannot have the same name"};
    }

    if (dcl_2.children[1]->type != Type::LONG) { 
        throw std::runtime_error{"Semantic Error: Second wain parameter must be of type long"};
    }
}

void semantic_check(const Node &node) {
    if (node.is_leaf_node()) return;

    const Rule &rule{std::get<Rule>(node.data)};

    if (rule == main_rule) check_main(node);

    if (rule == procedure_rule) {
        if (node.children[procedure_return_expr_idx]->type != Type::LONG) throw std::runtime_error{"Semantic Error: All functions must return type long"};
    }

    for (const auto &child : node.children) {
        semantic_check(*child);
    }
}

void output_typed_parse_tree(const std::unique_ptr<Node> &node, std::ostream &sink, std::size_t depth) {
    sink << std::string(depth, '\t');

    if (node->is_leaf_node()) {
        const Token &token{std::get<Token>(node->data)};
        sink << token.kind << " " << token.lexeme << node->type << '\n';
    } else {
        const Rule &rule{std::get<Rule>(node->data)};

        sink << rule.lhs;
        for (const std::string &symbol : rule.rhs) {
            sink << " " << symbol;
        }
        sink << node->type << '\n';

        for (const auto &child : node->children) {
            output_typed_parse_tree(child, sink, depth + 1);
        }
    }
}

void semantic_main(Node &root) {
    std::unordered_map<std::string, ProcedureInfo> hierarchical_symbol_table{};
    // maps procedure to its info: param_types, symbol_table, dec order

    int declaration_order{0};

    build_hierarchical_symbol_table(root, hierarchical_symbol_table, declaration_order);
    annotate_and_validate_all(root, hierarchical_symbol_table);
    semantic_check(root);
}

}
