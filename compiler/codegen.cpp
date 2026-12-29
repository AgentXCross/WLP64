#include <sstream>
#include <variant>

#include "codegen.h"
#include "rules.h"

namespace WLP64::Compiler {

void emit(std::ostream &sink, const std::string &instruction) {
    sink << instruction << "\n";
}

bool is_type_long(const std::unique_ptr<Node> &node) {
    return node->type == Type::LONG;
}

bool is_type_long_star(const std::unique_ptr<Node> &node) {
    return node->type == Type::LONG_STAR;
}

Type get_dcl_type(const Node *dcl_node) {
    const Node *type_node{dcl_node->children[0].get()};

    if (std::get<Rule>(type_node->data).rhs == std::vector<std::string>{"LONG"}) {
        return Type::LONG;
    }

    return Type::LONG_STAR;
}

std::string get_dcl_name(const Node *dcl_node) {
    const Node *id_node{dcl_node->children[1].get()};

    return std::get<Token>(id_node->data).lexeme;
}

void load_constant(std::ostream &sink, const Register &reg, std::int64_t value) {
    emit(sink, "ldr " + reg.str() + ", 8");
    emit(sink, "b 12");
    emit(sink, ".8byte " + std::to_string(value));
}

void push(std::ostream &sink, const Register &reg) {
    emit(sink, "stur " + reg.str() + ", [sp, -8]");
    emit(sink, "sub sp, sp, x8");
}

void pop(std::ostream &sink, const Register &reg) {
    emit(sink, "add sp, sp, x8");
    emit(sink, "ldur " + reg.str() + ", [sp, -8]");
}

std::string gen_label(CodeGenContext &ctx) {
    return std::string{"L" + std::to_string(ctx.label_counter++)};
}

void load_variable(std::ostream &sink, const std::string &name, const StackFrame &frame) {
    if (frame.variables.find(name) == frame.variables.end()) {
        throw std::logic_error{"Unexpected Error: Variable \"" + name + " \" does not exist"};
    }

    int offset_from_fp{frame.variables.at(name).offset};

    emit(sink, "ldur x0, [x29, " + std::to_string(offset_from_fp) + "]");
}

void store_variable(std::ostream &sink, const std::string &name, const StackFrame &frame) {
    if (frame.variables.find(name) == frame.variables.end()) {
        throw std::logic_error{"Unexpected Error: Variable \"" + name + " \" does not exist"};
    }

    int offset_from_fp{frame.variables.at(name).offset};

    emit(sink, "stur x0, [x29, " + std::to_string(offset_from_fp) + "]");
}

void load_procedure(std::ostream &sink, const std::string &name) {
    emit(sink, "ldr x0, 8");
    emit(sink, "b 12");
    emit(sink, ".8byte F" + name);
}

void gen_expr(std::ostream &sink, const std::unique_ptr<Node> &node, const StackFrame &frame, CodeGenContext &ctx) {
    // if (optimize_constant_folding(node, frame, ctx)) return;
    // if (optimize_algebraic_expr(node, frame, ctx)) return;
    // if (optimize_pointer_arithmetic(node, frame, ctx)) return;
    // if (optimize_simple_expr(node, frame, ctx)) return;

    const Rule rule{std::get<Rule>(node->data)};

    if (rule == expr_term) {
        gen_term(sink, node->children[0], frame, ctx);
    } else if (rule == expr_plus) {
        const std::unique_ptr<Node> &first_arg{node->children[0]};
        const std::unique_ptr<Node> &second_arg{node->children[2]};

        if (is_type_long(first_arg) && is_type_long(second_arg)) {
            gen_expr(sink, first_arg, frame, ctx);
            push(sink, Register{0});

            gen_term(sink, second_arg, frame, ctx);
            pop(sink, Register{1});

            emit(sink, "add x0, x1, x0");
        } else if (is_type_long(first_arg) && is_type_long_star(second_arg)) {
            gen_expr(sink, first_arg, frame, ctx);
            push(sink, Register{0});

            gen_term(sink, second_arg, frame, ctx);
            pop(sink, Register{1});

            emit(sink, "mul x1, x1, x8");
            emit(sink, "add x0, x1, x0");
        } else if (is_type_long_star(first_arg) && is_type_long(second_arg)) {
            gen_expr(sink, first_arg, frame, ctx);
            push(sink, Register{0});

            gen_term(sink, second_arg, frame, ctx);
            pop(sink, Register{1});

            emit(sink, "mul x0, x0, x8");
            emit(sink, "add x0, x1, x0");
        } else {
            throw std::logic_error{"Unexpected Error: Invalid type combination for +"};
        }
    } else if (rule == expr_minus) {
        const std::unique_ptr<Node> &first_arg{node->children[0]};
        const std::unique_ptr<Node> &second_arg{node->children[2]};

        if (is_type_long(first_arg) && is_type_long(second_arg)) {
            gen_expr(sink, first_arg, frame, ctx);
            push(sink, Register{0});

            gen_term(sink, second_arg, frame, ctx);
            pop(sink, Register{1});

            emit(sink, "sub x0, x1, x0");
        } else if (is_type_long_star(first_arg) && is_type_long(second_arg)) {
            gen_expr(sink, first_arg, frame, ctx);
            push(sink, Register{0});

            gen_term(sink, second_arg, frame, ctx);
            pop(sink, Register{1});

            emit(sink, "mul x0, x0, x8");
            emit(sink, "sub x0, x1, x0");
        } else if (is_type_long_star(first_arg) && is_type_long_star(second_arg)) {
            gen_expr(sink, first_arg, frame, ctx);
            push(sink, Register{0});

            gen_term(sink, second_arg, frame, ctx);
            pop(sink, Register{1});

            emit(sink, "sub x0, x1, x0");
            emit(sink, "sdiv x0, x0, x8");
        } else {
            throw std::logic_error{"Unexpected Error: Invalid type combination for -"};
        }
    } else {
        throw std::logic_error{"Unexpected Error: Unknown expr rule"};
    }
}

void gen_term(std::ostream &sink, const std::unique_ptr<Node> &node, const StackFrame &frame, CodeGenContext &ctx) {
    // if (optimize_constant_folding(node, frame, ctx)) return;
    // if (optimize_strength_reduction(node, frame, ctx)) return;
    // if (optimize_simple_term(node, frame, ctx)) return;

    const Rule &rule{std::get<Rule>(node->data)};

    if (rule == term_factor) {
        gen_factor(sink, node->children[0], frame, ctx);
    } else if (rule == term_star && is_type_long(node->children[0]) && is_type_long(node->children[2])) {
        gen_term(sink, node->children[0], frame, ctx);
        push(sink, Register{0});

        gen_factor(sink, node->children[2], frame, ctx);
        pop(sink, Register{1});

        emit(sink, "mul x0, x1, x0");
    } else if (rule == term_slash && is_type_long(node->children[0]) && is_type_long(node->children[2])) {
        gen_term(sink, node->children[0], frame, ctx);
        push(sink, Register{0});

        gen_factor(sink, node->children[2], frame, ctx);
        pop(sink, Register{1});

        emit(sink, "sdiv x0, x1, x0");
    } else if (rule == term_pct && is_type_long(node->children[0]) && is_type_long(node->children[2])) {
        gen_term(sink, node->children[0], frame, ctx); // a 
        push(sink, Register{0});

        gen_factor(sink, node->children[2], frame, ctx); // b
        pop(sink, Register{1});

        push(sink, Register{1}); // push additional copy of a

        // a is in x1, b is in x0
        emit(sink, "sdiv x1, x1, x0"); // x1 = a / b 
        emit(sink, "mul x1, x1, x0"); // x1 = (a / b) * b

        pop(sink, Register{0}); // x0 = a
        emit(sink, "sub x0, x0, x1"); // x0 = a - (a / b) * b
    } else {
        throw std::logic_error{"Unexpected Error: Unknown term rule or type combination"};
    }
}

void gen_factor(std::ostream &sink, const std::unique_ptr<Node> &node, const StackFrame &frame, CodeGenContext &ctx) {
    // if (optimize_constant_folding(node, frame, ctx)) return;

    const Rule &rule{std::get<Rule>(node->data)};

    if (rule == factor_num) {
        std::string constant{std::get<Token>(node->children[0]->data).lexeme};

        std::uint64_t value{std::stoull(constant)};
        load_constant(sink, Register{0}, value);
    } else if (rule == factor_id) {
        std::string id_name{std::get<Token>(node->children[0]->data).lexeme};

        load_variable(sink, id_name, frame);
    } else if (rule == factor_paren) {
        gen_expr(sink, node->children[1], frame, ctx);
    } else if (rule == factor_getchar) {
        load_constant(sink, Register{1}, 0xc000000000010000);

        emit(sink, "ldur x0, [x1, 0]");
    } else if (rule == factor_call_noargs) {
        push(sink, Register{29});
        push(sink, Register{30});

        std::string procedure_name{std::get<Token>(node->children[0]->data).lexeme};
        load_procedure(sink, procedure_name);
        emit(sink, "blr x0");

        pop(sink, Register{30});
        pop(sink, Register{29});
    } else if (rule == factor_call_args) {
        push(sink, Register{29});
        push(sink, Register{30});

        gen_arglist(sink, node->children[2], frame, ctx);

        std::string procedure_name{std::get<Token>(node->children[0]->data).lexeme};
        load_procedure(sink, procedure_name);
        emit(sink, "blr x0");

        pop(sink, Register{30});
        pop(sink, Register{29});
    } else if (rule == factor_null) {
        load_constant(sink, Register{0}, -65536);
    } else if (rule == factor_amp) {
        gen_lvalue(sink, node->children[1], frame, ctx);
    } else if (rule == factor_star) {
        gen_factor(sink, node->children[1], frame, ctx);
        emit(sink, "ldur x0, [x0, 0]");
    } else if (rule == factor_new) {
        gen_expr(sink, node->children[3], frame, ctx);

        emit(sink, "ldr x1, 8");
        emit(sink, "b 12");
        emit(sink, ".8byte new");

        push(sink, Register{30});
        push(sink, Register{29});

        emit(sink, "blr x1"); // x0 = address of the allocated block after the procedure runs

        pop(sink, Register{29});
        pop(sink, Register{30});

        emit(sink, "cmp x0, xzr"); // failed allocation returns 0
        
        emit(sink, "b.ne L" + std::to_string(ctx.label_counter)); // allocation succeeded
        emit(sink, "ldr x0, 8"); // if x0 = 0, allocation failed so put -65536 into x0
        emit(sink, "b 12");
        emit(sink, ".8byte -65536");
        emit(sink, "L" + std::to_string(ctx.label_counter++) + ":");
    } else {
        throw std::logic_error{"Unexpected Error: Unknown factor rule"};
    }
}

void gen_lvalue(std::ostream &sink, const std::unique_ptr<Node> &node, const StackFrame &frame, CodeGenContext &ctx) {
    const Rule &rule{std::get<Rule>(node->data)};

    if (rule == lvalue_id) { // puts the address of the identifier in x0
        const auto &id_node{node->children[0]};
        std::string id{std::get<Token>(id_node->data).lexeme};

        int offset{frame.variables.at(id).offset};
        load_constant(sink, Register{0}, offset);

        emit(sink, "add x0, x29, x0");

    } else if (rule == lvalue_star) {
        gen_factor(sink, node->children[1], frame, ctx);
    } else if (rule == lvalue_paren) {
        gen_lvalue(sink, node->children[1], frame, ctx);
    } else {
        throw std::logic_error{"Unexpected Error: Unknown lvalue rule"};
    }
}

void gen_test(
    std::ostream &sink,
    const std::unique_ptr<Node> &node, 
    const StackFrame &frame, 
    CodeGenContext &ctx,
    int branch_label_num 
) {
    // if (!optimize_simple_test(node, frame, ctx)) {
    gen_expr(sink, node->children[0], frame, ctx);
    push(sink, Register{0});

    gen_expr(sink, node->children[2], frame, ctx);
    pop(sink, Register{1});
    // }

    // lhs is in x1 and rhs is in x0
    const Rule &rule{std::get<Rule>(node->data)};
    emit(sink, "cmp x1, x0");

    const std::unique_ptr<Node> &first_arg{node->children[0]};
    // first and second args are already known to have the same type

    if (rule == test_eq) {
        emit(sink, "b.ne L" + std::to_string(branch_label_num));
    } else if (rule == test_ne) {
        emit(sink, "b.eq L" + std::to_string(branch_label_num));
    } else if (rule == test_lt) {
        if (is_type_long(first_arg)) emit(sink, "b.ge L" + std::to_string(branch_label_num));
        else if (is_type_long_star(first_arg)) emit(sink, "b.hs L" + std::to_string(branch_label_num));

    } else if (rule == test_le) {
        if (is_type_long(first_arg)) emit(sink, "b.gt L" + std::to_string(branch_label_num));
        else if (is_type_long_star(first_arg)) emit(sink, "b.hi L" + std::to_string(branch_label_num));

    } else if (rule == test_ge) {
        if (is_type_long(first_arg)) emit(sink, "b.lt L" + std::to_string(branch_label_num));
        else if (is_type_long_star(first_arg)) emit(sink, "b.lo L" + std::to_string(branch_label_num));

    } else if (rule == test_gt) {
        if (is_type_long(first_arg)) emit(sink, "b.le L" + std::to_string(branch_label_num));
        else if (is_type_long_star(first_arg)) emit(sink, "b.ls L" + std::to_string(branch_label_num));

    } else {
        throw std::logic_error{"Unexpected Error: Unknown test rule"};
    }
}

void gen_statement(std::ostream &sink, const std::unique_ptr<Node> &node, const StackFrame &frame, CodeGenContext &ctx) {
    const Rule &rule{std::get<Rule>(node->data)};

    if (rule == statement_assign) {
        // if (optimize_direct_assignment(node, frame, ctx)) return;

        gen_lvalue(sink, node->children[0], frame, ctx);
        push(sink, Register{0});

        gen_expr(sink, node->children[2], frame, ctx);
        pop(sink, Register{1});

        emit(sink, "stur x0, [x1, 0]");
    } else if (rule == statement_if) {
        // code(test) branch to else case if false
        // code(statements1) if case
        // b Lend
        // Lelse:
        //  code(statements2)
        // Lend:
        int else_branch_label_num{ctx.label_counter++}; // end_label_num = else_branch_label_num + 1
        int end_label_num{ctx.label_counter++};

        gen_test(sink, node->children[2], frame, ctx, else_branch_label_num);
        gen_statements(sink, node->children[5], frame, ctx); // if statements

        emit(sink, "b L" + std::to_string(end_label_num)); // branch to the end (skip the else case)
        emit(sink, "L" + std::to_string(else_branch_label_num) + ":");

        gen_statements(sink, node->children[9], frame, ctx); // else statements

        emit(sink, "L" + std::to_string(end_label_num) + ":");

    } else if (rule == statement_while) {
        // L#:
        // code(test) branch to Lend if false
        // code(statement)
        // b L#
        // Lend
        int loop_start_label_num{ctx.label_counter++};
        int end_label_num{ctx.label_counter++};

        emit(sink, "L" + std::to_string(loop_start_label_num) + ":");
        gen_test(sink, node->children[2], frame, ctx, end_label_num);
        gen_statements(sink, node->children[5], frame, ctx);

        emit(sink, "b L" + std::to_string(loop_start_label_num));
        emit(sink, "L" + std::to_string(end_label_num) + ":");

    } else if (rule == statement_println) {
        gen_expr(sink, node->children[2], frame, ctx);

        emit(sink, "ldr x1, 8");
        emit(sink, "b 12");
        emit(sink, ".8byte print");

        push(sink, Register{30});
        push(sink, Register{29});

        emit(sink, "blr x1");

        pop(sink, Register{29});
        pop(sink, Register{30});

    } else if (rule == statement_putchar) {
        gen_expr(sink, node->children[2], frame, ctx);

        load_constant(sink, Register{1}, 0xc000000000010008);

        emit(sink, "stur x0, [x1, 0]");

    } else if (rule == statement_delete) {
        gen_expr(sink, node->children[3], frame, ctx);

        emit(sink, "ldr x1, 8");
        emit(sink, "b 12");
        emit(sink, ".8byte -65536");

        emit(sink, "cmp x0, x1");
        emit(sink, "b.eq L" + std::to_string(ctx.label_counter)); // trying to delete NULL so skip call to delete

        emit(sink, "ldr x1, 8");
        emit(sink, "b 12");
        emit(sink, ".8byte delete");

        push(sink, Register{30});
        push(sink, Register{29});

        emit(sink, "blr x1");

        pop(sink, Register{29});
        pop(sink, Register{30});

        emit(sink, "L" + std::to_string(ctx.label_counter++) + ":");
    } else {
        throw std::logic_error{"Unexpected Error: Unknown statement rule"};
    }
}

void gen_statements(std::ostream &sink, const std::unique_ptr<Node> &node, const StackFrame &frame, CodeGenContext &ctx) {
    if (std::get<Rule>(node->data) == statements_rule) {
        gen_statements(sink, node->children[0], frame, ctx);
        gen_statement(sink, node->children[1], frame, ctx);
    } else if (std::get<Rule>(node->data).rhs[0] == ".EMPTY") {
    } else {
        throw std::logic_error{"Unexpected Error: Unknown statements rule"};
    }
}

void gen_dcls(std::ostream &sink, const std::unique_ptr<Node> &node, const StackFrame &frame, CodeGenContext &ctx) {
    const Rule &rule{std::get<Rule>(node->data)};

    // Push the declarations sequentially onto the stack

    if (rule == dcls_rule_num) {
        // generate the previous declarations first
        gen_dcls(sink, node->children[0], frame, ctx);

        const auto &num_node{node->children[dcl_val_idx]};
        std::int64_t val{std::stoll(std::get<Token>(num_node->data).lexeme)};

        load_constant(sink, Register{0}, val);
        push(sink, Register{0});

    } else if (rule == dcls_rule_null) {
        // generate previous declarations first
        gen_dcls(sink, node->children[0], frame, ctx);

        load_constant(sink, Register{0}, -65536); // NULL is address -65536
        push(sink, Register{0});

    } else if (rule.rhs.at(0) == ".EMPTY") {
    } else {
        throw std::logic_error{"Unexpected Error: Unknown dcl rule"};
    }
}

void gen_main(std::ostream &sink, const std::unique_ptr<Node> &main_node, CodeGenContext &ctx) {
    emit(sink, "Fwain: ");

    load_constant(sink, Register{8}, 8); // x8 = 8 is permanent across the entire program

    const StackFrame &wain_frame{ctx.frames.at("wain")};

    push(sink, Register{0}); // push first arg of wain
    push(sink, Register{1}); // push second arg of wain

    const auto &wain_dcl_1{main_node->children[wain_first_param_idx]};

    push(sink, Register{30});
    emit(sink, "ldr x0, 8");
    emit(sink, "b 12");
    emit(sink, ".8byte init");

    if (get_dcl_type(wain_dcl_1.get()) == Type::LONG_STAR) { // first wain param is long*
        emit(sink, "blr x0");
    } else { // both wain params are long
        emit(sink, "sub x1, x1, x1"); // init expects 0 in x1 if there is no input array
        emit(sink, "blr x0");
    }

    pop(sink, Register{30});

    gen_prolog(sink, wain_frame);
    gen_dcls(sink, main_node->children[wain_dcls_idx], wain_frame, ctx);
    gen_statements(sink, main_node->children[wain_statements_idx], wain_frame, ctx);
    gen_expr(sink, main_node->children[return_expr_idx], wain_frame, ctx);
    gen_epilog(sink, wain_frame);

    emit(sink, "");
}

void gen_procedure(std::ostream &sink, const std::unique_ptr<Node> &node, CodeGenContext &ctx) {
    const auto &id_node{node->children[procedure_name_idx]};
    std::string procedure_name{std::get<Token>(id_node->data).lexeme};

    const auto &params_node{node->children[procedure_params_idx]};
    const auto &dcls_node{node->children[procedure_dcl_idx]};
    const auto &statements_node{node->children[procedure_statements_idx]};
    const auto &return_expr_node{node->children[procedure_return_expr_idx]};

    emit(sink, "F" + procedure_name + ":");

    const StackFrame &procedure_stack_frame{ctx.frames.at(procedure_name)};

    gen_prolog(sink, procedure_stack_frame);
    gen_dcls(sink, dcls_node, procedure_stack_frame, ctx);
    push(sink, Register{1}); // all procedures only ever modify x0 (ret value) and x1 so only x1 need be preserved
    gen_statements(sink, statements_node, procedure_stack_frame, ctx);
    gen_expr(sink, return_expr_node, procedure_stack_frame, ctx);
    pop(sink, Register{1});
    gen_epilog(sink, procedure_stack_frame);

    emit(sink, "");
}

void gen_procedures(std::ostream &sink, const std::unique_ptr<Node> &node, CodeGenContext &ctx) {
    const Rule &rule{std::get<Rule>(node->data)};

    if (rule == procedures_main) {
        gen_main(sink, node->children[0], ctx);
    } else if (rule == procedure_creation_rule) {
        gen_procedure(sink, node->children[0], ctx);
        gen_procedures(sink, node->children[1], ctx);
    } else {
        throw std::logic_error{"Unexpected Error: Unknown procedures rule"};
    }
}

void gen_prolog(std::ostream &sink, const StackFrame &frame) {
    emit(sink, "sub x29, sp, x8"); // set the stack pointer
}

void gen_epilog(std::ostream &sink, const StackFrame &frame) {
    emit(sink, "add sp, x29, x8"); 

    for (int i{0}; i < frame.parameter_count; ++i) {
        emit(sink, "add sp, sp, x8");
    }

    emit(sink, "br x30");
}

void gen_arglist(std::ostream &sink, const std::unique_ptr<Node> &node, const StackFrame &frame, CodeGenContext &ctx) {
    const Rule &rule{std::get<Rule>(node->data)};

    if (rule == arglist_expr) {
        gen_expr(sink, node->children[0], frame, ctx);
        push(sink, Register{0});
    } else if (rule == arglist_comma) {
        gen_expr(sink, node->children[0], frame, ctx);
        push(sink, Register{0});

        gen_arglist(sink, node->children[2], frame, ctx);
    } else {
        throw std::logic_error{"Unexpected Error: Unknown arglist rule"};
    }
}

void init_codegen_context(CodeGenContext &ctx, const std::unique_ptr<Node> &root) {
    if (root->is_leaf_node()) return;

    const Rule &rule{std::get<Rule>(root->data)};

    if (rule.rhs.size() == 1 && rule.rhs[0] == ".EMPTY") return;

    if (rule == main_rule) {
        // main -> LONG WAIN LPAREN dcl COMMA dcl RPAREN LBRACE dcls statements RETURN expr SEMI RBRACE
        const auto &dcl1{root->children[wain_first_param_idx]};
        const auto &dcl2{root->children[wain_second_param_idx]};

        auto &wain_frame{ctx.frames["wain"]};

        wain_frame.variables[get_dcl_name(dcl1.get())] = Variable{get_dcl_type(dcl1.get()), 16};
        wain_frame.variables[get_dcl_name(dcl2.get())] = Variable{get_dcl_type(dcl2.get()), 8};    
        
        wain_frame.parameter_count = 2;

        // accumulate the declarations then traverse the section from the back
        // because the grammar is left recursive so we see the first declaration last
        std::vector<const Node *> declarations{};
        const Node *dcls_node{root->children[wain_dcls_idx].get()};

        while (std::get<Rule>(dcls_node->data) == dcls_rule_num ||
                std::get<Rule>(dcls_node->data) == dcls_rule_null
        ) {
            declarations.push_back(dcls_node->children[1].get());
            dcls_node = dcls_node->children[0].get();
        }

        int offset{0};

        for (auto it{declarations.rbegin()}; it != declarations.rend(); ++it) {
            wain_frame.variables[get_dcl_name(*it)] = Variable{get_dcl_type(*it), offset};

            offset -= 8;
        }

        return;
    }

    if (rule == procedure_rule) {
        // procedure -> LONG ID LPAREN params RPAREN LBRACE dcls statements RETURN expr SEMI RBRACE
        const auto &name_node{root->children[procedure_name_idx]};
        const auto &params_node{root->children[procedure_params_idx]};

        std::vector<const Node *> param_dcl_nodes{};
        std::vector<const Node *> local_dcl_nodes{};

        std::string name{std::get<Token>(name_node->data).lexeme};
        auto &procedure_frame{ctx.frames[name]};

        // accumulate param_nodes
        // param_nodes are in order since the propagation rule is right recursive
        if (std::get<Rule>(params_node->data) == params_rule) {
            const Node *paramlist_node{params_node->children[0].get()};

            while (std::get<Rule>(paramlist_node->data) == paramlist_comma) {
                param_dcl_nodes.push_back(paramlist_node->children[0].get());
                paramlist_node = paramlist_node->children[2].get();
            }

            param_dcl_nodes.push_back(paramlist_node->children[0].get());
        }

        // accumulate local declaraction nodes
        // local declaration nodes are in reverse order since the propagation rule is left recursive
        const Node *dcls_node{root->children[procedure_dcl_idx].get()};
        while (std::get<Rule>(dcls_node->data) == dcls_rule_num || std::get<Rule>(dcls_node->data) == dcls_rule_null) {
            local_dcl_nodes.push_back(dcls_node->children[1].get());
            dcls_node = dcls_node->children[0].get();
        }

        // populate the procedure frame
        int param_offset{8};
        int local_offset{0};

        procedure_frame.parameter_count = param_dcl_nodes.size();

        for (auto it{param_dcl_nodes.rbegin()}; it != param_dcl_nodes.rend(); ++it) {
            procedure_frame.variables[get_dcl_name(*it)] = Variable{get_dcl_type(*it), param_offset};
            param_offset += 8;
        }

        for (auto it{local_dcl_nodes.rbegin()}; it != local_dcl_nodes.rend(); ++it) {
            procedure_frame.variables[get_dcl_name(*it)] = Variable{get_dcl_type(*it), local_offset};
            local_offset -= 8;
        }

        return;
    }

    for (const auto &child : root->children) {
        init_codegen_context(ctx, child);
    }
}

void codegen_main(const std::unique_ptr<Node> &root, std::ostream &sink) {
    CodeGenContext ctx{};
    init_codegen_context(ctx, root);

    emit(sink, "b Fwain");
    gen_procedures(sink, root->children[1], ctx);
}

}
