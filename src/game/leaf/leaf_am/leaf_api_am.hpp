#pragma once
// Leaf group leaf_am: entry points other groups call.
#include <cstdint>

namespace leaf {

void Refresh_Key_Values(void* self);  // 0x1404c4e30
bool Is_Object_Owned_By(std::uint64_t self, void* owner, void* object);  // 0x14048df20

}  // namespace leaf

namespace leaf {std::uint64_t Production_Group_Value_AM(void* self,std::int32_t group,std::int32_t index);}
