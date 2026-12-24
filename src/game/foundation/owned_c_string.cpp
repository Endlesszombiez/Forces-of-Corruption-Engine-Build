#include "game/foundation/owned_c_string.hpp"
#include "game/foundation/memory.hpp"
#include <cstring>
namespace foundation {
void Assign_Owned_C_String(void* object, const char* text) {
    auto& name = *reinterpret_cast<char**>(static_cast<unsigned char*>(object) + 8);
    if (name) { Deallocate(name); name = nullptr; }
    if (text) {
        const auto bytes = std::strlen(text) + 1;
        name = static_cast<char*>(Allocate(bytes));
        std::memcpy(name, text, bytes);
    }
}
}
