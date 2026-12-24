#include "tokenization.hpp"
#include "core/hook.hpp"
#include <cstring>

namespace foundation {
char* Tokenize(char* text, const char* delimiters) {
    return std::strtok(text, delimiters);
}
}
REIMPL_REPLACE(0x1407802c4, foundation::Tokenize);
