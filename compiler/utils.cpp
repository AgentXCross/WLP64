#include "utils.h"

namespace WLP64::Compiler {

std::vector<std::string> string_to_vector(const std::string &str) {
    std::istringstream iss{str};

    std::vector<std::string> str_vec{};
    std::string s{};

    while(iss >> s) {
        str_vec.push_back(s);
    }

    return str_vec;
}

}