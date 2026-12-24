#include "integer_parsing.hpp"
#include "core/hook.hpp"
#include <cstdlib>

namespace foundation {
std::int32_t Parse_Integer(const char* text) {
    return std::atoi(text);
}
double Parse_Double(const char* text) {
    return std::atof(text);
}
}
REIMPL_REPLACE(0x140775f84, foundation::Parse_Integer);
REIMPL_REPLACE(0x1407857c4, foundation::Parse_Double);
