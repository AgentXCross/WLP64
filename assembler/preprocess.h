// Preprocessing Phase: Remove comments, remove and record import/export directives
#pragma once

#include <vector>
#include <unordered_set>
#include <string>
#include <iostream>
#include <cstddef>

namespace WLP64::Assembler {

struct SourceLine {
    std::string text;
    std::size_t line_number;
};

struct PreprocessedAssembly {
    std::vector<SourceLine> lines{};
    std::unordered_set<std::string> imports{};
    std::unordered_set<std::string> exports{};
};

PreprocessedAssembly preprocess(std::istream &source);

}
