// WLP4 DFA 

#include <string>

namespace WLP64::Compiler {

const std::string ALPHABET{".ALPHABET"};
const std::string STATES{".STATES"};
const std::string TRANSITIONS{".TRANSITIONS"};
const std::string INPUT{".INPUT"};
const std::string EMPTY{".EMPTY"};

const std::string WLP4_DFA{
    std::string{".ALPHABET\n"} +
    "a-z\n" +
    "A-Z\n" +
    "0-9\n" +
    "= < > !\n" +
    "+ - / * & , ; %\n" +
    "{\n" +
    "}\n" +
    "[\n" +
    "]\n" +
    "(\n" +
    ")\n" +
    ".STATES\n" +
    "start\n" +
    "identifier!\n" +
    "zero!\n" +
    "number!\n" +
    "single_char_ops!\n" +
    "becomes!\n" +
    "lt!\n" +
    "gt!\n" +
    "exclamation\n" +
    "comparison!\n" +
    "brackets!\n" +
    ".TRANSITIONS\n" +
    "start a-z A-Z identifier\n" +
    "start 0 zero\n" +
    "start 1-9 number\n" +
    "start + - / * & , ; % single_char_ops\n" +
    "start { } [ ] ( ) brackets\n" +
    "start < lt\n" +
    "start > gt\n" +
    "start ! exclamation\n" +
    "start = becomes\n" +
    "identifier a-z A-Z 0-9 identifier\n" +
    "number 0-9 number\n" +
    "lt = comparison\n" +
    "gt = comparison\n" +
    "becomes = comparison\n" +
    "exclamation = comparison\n" +
    ".INPUT\n"
};

}
