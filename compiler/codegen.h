// Code Generation Phase: Augmented Parse Tree -> ARM64 Assembly
#pragma once

#include <string>
#include <iostream>
#include <memory>
#include <cstdint>
#include <limits>

#include "structs.h"

// values are almost always loaded into x0
// procedure label is always F + procedure name

namespace WLP64::Compiler {

namespace Optimizations {

}

void emit(std::ostream &sink, const std::string &instruction);

bool is_type_long(const std::unique_ptr<Node> &node);
bool is_type_long_star(const std::unique_ptr<Node> &node);

Type get_dcl_type(const Node *dcl_node);
std::string get_dcl_name(const Node *dcl_node);

// Load-and-skip a constant
void load_constant(std::ostream &sink, const Register &reg, std::int64_t value);

// push a register onto the stack
void push(std::ostream &sink, const Register &reg);
// pop from the stack into a reg
void pop(std::ostream &sink, const Register &reg);

// generate a label
std::string gen_label(CodeGenContext &ctx);

// load a variables value into x0
void load_variable(std::ostream &sink, const std::string &name, const StackFrame &frame);
// puts the value in x0 into the variable's slot
void store_variable(std::ostream &sink, const std::string &name, const StackFrame &frame);

// load a procedures location into x0
void load_procedure(std::ostream &sink, const std::string &name);

// results of expr, term and factor are always put into x0
void gen_expr(std::ostream &sink, const std::unique_ptr<Node> &node, const StackFrame &frame, CodeGenContext &ctx);
void gen_term(std::ostream &sink, const std::unique_ptr<Node> &node, const StackFrame &frame, CodeGenContext &ctx);
void gen_factor(std::ostream &sink, const std::unique_ptr<Node> &node, const StackFrame &frame, CodeGenContext &ctx);

// code(lvalue) puts the address of the lvalue into x0
void gen_lvalue(std::ostream &sink, const std::unique_ptr<Node> &node, const StackFrame &frame, CodeGenContext &ctx);

// if the test returns false, branch to branch_label_num
void gen_test(
    std::ostream &sink,
    const std::unique_ptr<Node> &node, 
    const StackFrame &frame, 
    CodeGenContext &ctx,
    int branch_label_num 
);

void gen_statement(std::ostream &sink, const std::unique_ptr<Node> &node, const StackFrame &frame, CodeGenContext &ctx);
void gen_statements(std::ostream &sink, const std::unique_ptr<Node> &node, const StackFrame &frame, CodeGenContext &ctx);

void gen_dcls(std::ostream &sink, const std::unique_ptr<Node> &node, const StackFrame &frame, CodeGenContext &ctx);

void gen_main(std::ostream &sink, const std::unique_ptr<Node> &main_node, CodeGenContext &ctx);
void gen_procedure(std::ostream &sink, const std::unique_ptr<Node> &node, CodeGenContext &ctx);
void gen_procedures(std::ostream &sink, const std::unique_ptr<Node> &node, CodeGenContext &ctx);

// sets the stack pointer
void gen_prolog(std::ostream &sink, const StackFrame &frame);
// pops the entire stack frame
void gen_epilog(std::ostream &sink, const StackFrame &frame);

void gen_arglist(std::ostream &sink, const std::unique_ptr<Node> &node, const StackFrame &frame, CodeGenContext &ctx);

void init_codegen_context(CodeGenContext &ctx, const std::unique_ptr<Node> &root);

void codegen_main(const std::unique_ptr<Node> &root, std::ostream &sink);

}
