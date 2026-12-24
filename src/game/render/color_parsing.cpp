#include "color_parsing.hpp"
#include "game/foundation/integer_parsing.hpp"
#include "game/foundation/tokenization.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include <string>

namespace engine::graphics {
bool Parse_Font_Color(const char* text, float* output) {
    // Original delimiter bytes at 0x140804260 are comma followed by NUL.
    constexpr char delimiters[] = ",";
    std::string buffer(text);
    auto* token = foundation::Tokenize(buffer.data(), delimiters);
    std::int32_t components[4];
    for (int i = 0; i < 4; ++i) {
        if (!token) return false;
        components[i] = foundation::Parse_Integer(token);
        if (i != 3) token = foundation::Tokenize(nullptr, delimiters);
    }
    Float4_From_Bytes(output, components[0], components[1], components[2], components[3]);
    return true;
}
}
