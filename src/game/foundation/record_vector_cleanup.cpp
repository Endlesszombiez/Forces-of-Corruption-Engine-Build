#include "record_vector_cleanup.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/statics/static_templates.hpp"
#include <bit>
#include <cstdint>

namespace foundation {
void Tidy_Trivial_Vector24(void* object) {
    statics::Tidy_Vector<24>(static_cast<std::uint8_t**>(object));
}
void Destroy_Reference_Record_Vector80(void* object) {
    auto** vector=static_cast<std::uint8_t**>(object);
    if(!vector[0])return;
    leaf::Destroy_Lua_Record_Range_MC(vector[0],vector[1]);
    // Reload both bounds after the callback. Match SUB64 and signed /80 before
    // the allocator's unsigned size multiplication, including a moved header.
    const auto delta=reinterpret_cast<std::uintptr_t>(vector[2])-reinterpret_cast<std::uintptr_t>(vector[0]);
    const auto count=static_cast<std::uint64_t>(std::bit_cast<std::int64_t>(delta)/80);
    statics::Deallocate<80>(nullptr,vector[0],count);
    vector[0]=vector[1]=vector[2]=nullptr;
}
void* Destroy_Reference_Record_Range80(void*,void* first,void* last) {
    leaf::Destroy_Lua_Record_Range_MC(first,last);
    return last;
}
}
