#include <iostream>
#include <vector>
#include <memory>

#include "compiler.h"
#include "scanner.h"
#include "parser.h"
#include "semantic.h"
#include "codegen.h"
#include "structs.h"

namespace WLP64::Compiler {

void compile(std::istream &source, std::ostream &sink) {
    std::vector<Token> tokenized_program{scanner_main(source)}; // 1. Scanning
    std::unique_ptr<Node> parse_tree{parser_main(tokenized_program)}; // 2. Parsing 
    semantic_main(*parse_tree); // 3. Semantic Analysis
    codegen_main(parse_tree, sink); // 4. Code Generation
}

}
