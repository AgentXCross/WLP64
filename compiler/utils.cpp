#include <sstream>

#include "utils.h"

namespace WLP64::Compiler {

std::ostream &operator<<(std::ostream &sink, Type t) {
    if (t == Type::LONG) {
        sink << " : long";
    } else if (t == Type::LONG_STAR) {
        sink << " : long*";
    }

    return sink;
}

std::vector<std::string> string_to_vector(const std::string &str) {
    std::istringstream iss{str};

    std::vector<std::string> str_vec{};
    std::string s{};

    while(iss >> s) {
        str_vec.push_back(s);
    }

    return str_vec;
}

bool operator==(const Rule &r1, const Rule &r2) {
    return r1.lhs == r2.lhs && r1.rhs == r2.rhs;
}

}