#include <cstdint>
#include <string>
#include <variant>
#include <vector>

namespace WLP64::Shared {

struct ARMCOMHeader {
    std::uint32_t cookie; // b 20
    std::uint64_t end_module;
    std::uint64_t end_code;
};

struct REL {
    std::uint64_t location;
};

struct ESR {
    std::uint64_t location;
    std::string symbol;
};

struct ESD {
    std::uint64_t location;
    std::string symbol;
};

using ARMCOMEntry = std::variant<REL, ESR, ESD>;

// Represents an ARMCOM file
struct ARMCOM {
    ARMCOMHeader header; 
    std::vector<std::uint8_t> machine_code; // little endian
    std::vector<ARMCOMEntry> footer;
};

void write_armcom(std::ostream &sink, const ARMCOM &object); // write the binary
ARMCOM read_armcom(std::istream &source);

}
