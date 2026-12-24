#pragma once
// Leaf routines in group leaf_es that other recovered code calls directly.
// The object parameter is untyped; the definition casts to its own layout.
// The original name is unknown.
#include <cstdint>

namespace leaf {

void Reset_Flag_And_Notify_Entry(void* self); // 0x1403dd740
void Render_Component_List_2940_ES(void* self); // 0x1403de0a0
void Render_Component_List_2958_ES(void* self); // 0x1403dd840

std::int32_t Count_Entries_With_Child_Id(void* self, std::int32_t id);  // 0x1403f6d90

}  // namespace leaf
