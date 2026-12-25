// WLP4 CFG Production Rules

#pragma once

#include "structs.h"
#include "utils.h"

namespace WLP64::Compiler {

// wain
const Rule procedures_main {
    "procedures",
    string_to_vector("main")
};

const Rule main_rule {
    "main", 
    string_to_vector("LONG WAIN LPAREN dcl COMMA dcl RPAREN LBRACE dcls statements RETURN expr SEMI RBRACE")
};

const int wain_first_param_idx{3};
const int wain_second_param_idx{5};
const int wain_dcls_idx{8};
const int wain_statements_idx{9};
const int return_expr_idx{11};

// procedures
const Rule procedure_creation_rule {
    "procedures",
    string_to_vector("procedure procedures")
};

const Rule procedure_rule {
    "procedure",
    string_to_vector("LONG ID LPAREN params RPAREN LBRACE dcls statements RETURN expr SEMI RBRACE")
};

const int procedure_params_idx{3};
const int procedure_dcl_idx{6};
const int procedure_name_idx{1};
const int procedure_statements_idx{7};
const int procedure_return_expr_idx{9};

// dcls
const Rule dcls_rule_num{"dcls", string_to_vector("dcls dcl BECOMES NUM SEMI")};
const Rule dcls_rule_null{"dcls", string_to_vector("dcls dcl BECOMES NULL SEMI")}; // ignore the empty production one
const int dcl_node_idx{1};
const int dcl_val_idx{3};

const Rule dcl_rule{"dcl", string_to_vector("type ID")};

const Rule type_long{"type", string_to_vector("LONG")};
const Rule type_long_star{"type", string_to_vector("LONG STAR")};

// params and args
const Rule params_rule{"params", string_to_vector("paramlist")};

const Rule paramlist_dcl{"paramlist", string_to_vector("dcl")};
const Rule paramlist_comma{"paramlist", string_to_vector("dcl COMMA paramlist")};

const Rule arglist_expr{"arglist", string_to_vector("expr")};
const Rule arglist_comma{"arglist", string_to_vector("expr COMMA arglist")};


// expr
const Rule expr_term{"expr", string_to_vector("term")};
const Rule expr_plus{"expr", string_to_vector("expr PLUS term")};
const Rule expr_minus{"expr", string_to_vector("expr MINUS term")};

// terms
const Rule term_factor{"term", string_to_vector("factor")};
const Rule term_star{"term", string_to_vector("term STAR factor")};
const Rule term_slash{"term", string_to_vector("term SLASH factor")};
const Rule term_pct{"term", string_to_vector("term PCT factor")};

// factors
const Rule factor_id{"factor", string_to_vector("ID")};
const Rule factor_num{"factor", string_to_vector("NUM")};
const Rule factor_null{"factor", string_to_vector("NULL")};
const Rule factor_paren{"factor", string_to_vector("LPAREN expr RPAREN")};

const Rule factor_amp{"factor", string_to_vector("AMP lvalue")};
const Rule factor_star{"factor", string_to_vector("STAR factor")};
const Rule factor_new{"factor", string_to_vector("NEW LONG LBRACK expr RBRACK")};

const Rule factor_getchar{"factor", string_to_vector("GETCHAR LPAREN RPAREN")};
const Rule factor_call_noargs{"factor", string_to_vector("ID LPAREN RPAREN")};
const Rule factor_call_args{"factor", string_to_vector("ID LPAREN arglist RPAREN")};

// lvalue
const Rule lvalue_id{"lvalue", string_to_vector("ID")};
const Rule lvalue_star{"lvalue", string_to_vector("STAR factor")};
const Rule lvalue_paren{"lvalue", string_to_vector("LPAREN lvalue RPAREN")};

// statements
const Rule statements_rule{"statements", string_to_vector("statements statement")};
const Rule statement_assign{"statement", string_to_vector("lvalue BECOMES expr SEMI")};
const Rule statement_if{"statement", string_to_vector("IF LPAREN test RPAREN LBRACE statements RBRACE ELSE LBRACE statements RBRACE")};
const Rule statement_while{"statement", string_to_vector("WHILE LPAREN test RPAREN LBRACE statements RBRACE")};
const Rule statement_println{"statement", string_to_vector("PRINTLN LPAREN expr RPAREN SEMI")};
const Rule statement_putchar{"statement", string_to_vector("PUTCHAR LPAREN expr RPAREN SEMI")};
const Rule statement_delete{"statement", string_to_vector("DELETE LBRACK RBRACK expr SEMI")};

// comparisions
const Rule test_eq{"test", string_to_vector("expr EQ expr")};
const Rule test_ne{"test", string_to_vector("expr NE expr")};
const Rule test_lt{"test", string_to_vector("expr LT expr")};
const Rule test_le{"test", string_to_vector("expr LE expr")};
const Rule test_ge{"test", string_to_vector("expr GE expr")};
const Rule test_gt{"test", string_to_vector("expr GT expr")};

}
