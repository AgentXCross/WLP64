#include <string>
#include <vector>

#include "structs.h"

namespace WLP64::Compiler {

// string to vector separated by spaces
std::vector<std::string> string_to_vector(const std::string &str);

bool operator==(const Rule &r1, const Rule &r2);

}
