#pragma once

#include <istream>
#include <ostream>

namespace WLP64::Compiler {

// Takes source code from source, compiles and outputs to sink
void compile(std::istream &source, std::ostream &sink);

}
