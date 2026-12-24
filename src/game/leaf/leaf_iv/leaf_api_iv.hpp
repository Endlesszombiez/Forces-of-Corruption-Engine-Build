#pragma once
// Entry points in other leaf groups that leaf_iv calls directly. Their
// definitions sit in anonymous namespaces (or are not declared in a header), so
// each owner has a one-line leaf:: wrapper appended at the end of its .cpp.
#include <cstdint>

namespace leaf {

bool Back_Entry_Has_Id(void* owner, std::int32_t id);                   // 0x1401c1e90 (leaf_a/list_lookup.cpp)
void* Record12_Copy_At_Index_Or_Zero(void* self, void* out, std::uint32_t index);  // 0x140556710 (leaf_t/leaf_t.cpp)

}  // namespace leaf
namespace leaf { bool Game_Tutorial_Flag_IV(void*,void*,double*); bool Game_Elapsed_Time_IV(void*,void*,double*); }

namespace leaf {
void Sort_Avoidance_Candidates_IV(void** first, void** last, const float* origin);
// Existing native188530: one random record and optional twelve-byte outputs.
void Pick_Random_Record_IV(const void* owner,void* first,void* second,std::uint8_t state);
}
