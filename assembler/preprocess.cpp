#include <sstream>
#include <stdexcept>

#include "preprocess.h"

namespace WLP64::Assembler {

// currently doesn't validate the imported/exported label name 
PreprocessedAssembly preprocess(std::istream &source) {
    std::size_t curr_line_number{0};
    std::string line{};

    std::vector<SourceLine> lines{};
    std::unordered_set<std::string> imports{};
    std::unordered_set<std::string> exports{};

    while (std::getline(source, line)) {
        ++curr_line_number;

        std::size_t pos{line.find("//")};
        if (pos != std::string::npos) {
            line.erase(pos); // remove the comment if there is one
        }

        std::istringstream iss{line};

        std::string token{};
        std::vector<std::string> line_vec{};
        while (iss >> token) {
            line_vec.push_back(token);
        }

        if (line_vec.empty()) continue;

        if (line_vec[0] == ".export" || line_vec[0] == ".import") {
            if (line_vec.size() != 2) throw std::runtime_error{"Preprocessing Error: Invalid import or export directive on line " + std::to_string(curr_line_number)};

            const std::string &symbol{line_vec[1]};

            if (line_vec[0] == ".export") {
                if (exports.find(symbol) != exports.end()) throw std::runtime_error{"Preprocessing Error: Duplicate export of \"" + symbol + "\""};

                exports.insert(symbol);
            } else if (line_vec[0] == ".import") {
                if (imports.find(symbol) != imports.end()) throw std::runtime_error{"Preprocessing Error: Duplicate insert of \"" + symbol + "\""};

                imports.insert(symbol);
            }

            continue; // don't append the import/export lines
        }

        lines.push_back(SourceLine{line, curr_line_number});
    }

    return PreprocessedAssembly{std::move(lines), std::move(imports), std::move(exports)};
}

}
