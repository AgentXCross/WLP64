// Semantic Phase: Parse Tree -> Augmented Parse Tree 
#include <string>
#include <unordered_map>
#include <vector>
#include <memory>

#include "structs.h"

namespace WLP64::Compiler {

namespace TypeChecking{
    Type check_addition(Type left, Type right);
    Type check_subtraction(Type left, Type right);
    Type check_mul_div_mod(Type left, Type right);
    Type check_deref(Type t);
    Type check_addressof(Type t);
    Type check_new(Type t);
}

using ProcedureTable = std::unordered_map<std::string, ProcedureInfo>;

// Collects argument types so that the compiler can check that the argument types match the types expected by a procedure
std::vector<Type> collect_arg_types(const Node &arglist_node);

// adds a parameter to info.param_types and to info.symbol_table
void add_parameter(const Node &dcl_node, ProcedureInfo &info);

// builds the symbol table for one procedure
void build_symbol_table(const Node &node, ProcedureInfo &info);
// builds the hierarchical_symbol_table
void build_hierarchical_symbol_table(const Node &node, ProcedureTable &hierarchical_symbol_table, int &declaration_order);

// annotates types in a single procedure, then checks that operand types are valid
void annotate_and_validate_types(Node &node, const std::string &curr_procedure_name, const std::unordered_map<std::string, Type> &curr_symbol_table, const ProcedureTable &hierarchical_symbol_table);
void annotate_and_validate_all(Node &node,const ProcedureTable &hierarchical_symbol_table);

// ensure return type is long, parameters have different names, second param must be long
void check_main(const Node &node);
void semantic_check(const Node &node);

void output_typed_parse_tree(const std::unique_ptr<Node> &node, std::ostream &sink, std::size_t depth = 0);

void semantic_main(Node &root);

}
