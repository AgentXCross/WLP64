#include <exception>
#include <iostream>
#include <string>
#include <fstream>

#include "compiler.h"
#include "scanner.h"
#include "parser.h"
#include "semantic.h"
#include "codegen.h"
#include "structs.h"

// Input file must be a .wlp4 file
// Flags (max 1, min 0) comes before the input file name:
// -s produces a .wlp4scan file containing the token sequence
// -p produces a .wlp4parse file containing the untyped parse tree
// -t produces a .wlp4type file containing the typed parse tree
// no flag or -c produces a .arm64 file containing the assembly program

// ./wlp4-compiler <flag> <filename.wlp4>

int main(int argc, char *argv[]) {
    std::string filename{};
    char flag{};

    if (argc == 2) {
        filename = std::string{argv[1]};
        flag = 'c';
    } else if (argc == 3) {
        filename = std::string{argv[2]};
        std::string flag_str{std::string{argv[1]}};

        if (flag_str.size() != 2 || flag_str[0] != '-') {
            std::cerr << "Invalid flag format.\n";
            return 1;
        }

        flag = flag_str[1]; 
        if (flag != 'c' && flag != 's' && flag != 'p' && flag != 't') {
            std::cerr << "Invalid flag. Options are -s, -p, -t, -c.\n";
            return 1;
        }
    } else {
        std::cerr << "Invalid number of command-line args. Expected 1 or 2.\n";
        return 1;
    }

    std::size_t pos{filename.rfind('.')};
    std::string extension{filename.substr(pos + 1)};

    if (extension != "wlp4") {
        std::cerr << "Input file must be a .wlp4 file.\n";
        return 1;
    }

    std::ifstream ifs{filename};

    if (!ifs) {
        std::cerr << "Input file does not exist.\n";
        return 1;
    }

    std::string file_without_extension{filename.substr(0, pos)};
    std::string output_file{file_without_extension};

    switch (flag) {
        case 'c':
            output_file += ".arm64";
            break;
        case 's':
            output_file += ".wlp4scan";
            break;
        case 'p':
            output_file += ".wlp4parse";
            break;
        case 't':
            output_file += ".wlp4type";
            break;
    }

    std::ofstream ofs{output_file};

    if (!ofs) {
        std::cerr << "Cannot create output file.\n";
        return 1;
    }

    try {
        if (flag == 'c') WLP64::Compiler::compile(ifs, ofs);
        else if (flag == 's') {
            std::vector<WLP64::Compiler::Token> tokenized_program{WLP64::Compiler::scanner_main(ifs)};
            WLP64::Compiler::output_tokens(tokenized_program, ofs);
        } else if (flag == 'p') {
            std::vector<WLP64::Compiler::Token> tokenized_program{WLP64::Compiler::scanner_main(ifs)};
            std::unique_ptr<WLP64::Compiler::Node> parse_tree{WLP64::Compiler::parser_main(tokenized_program)};
            WLP64::Compiler::output_parse_tree(parse_tree, ofs);
        } else if (flag == 't') {
            std::vector<WLP64::Compiler::Token> tokenized_program{WLP64::Compiler::scanner_main(ifs)};
            std::unique_ptr<WLP64::Compiler::Node> parse_tree{WLP64::Compiler::parser_main(tokenized_program)};
            WLP64::Compiler::semantic_main(*parse_tree);
            WLP64::Compiler::output_typed_parse_tree(parse_tree, ofs);
        }
    } catch (const std::exception &e) {
        std::cerr << e.what() << "\n";
        return 1;
    } catch (...) {
        std::cerr << "Unknown Error\n";
        return 1;
    }

    return 0;
}
