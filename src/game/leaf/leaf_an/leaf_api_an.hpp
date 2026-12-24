#pragma once
// Leaf group leaf_an: entry points other groups call.
#include <cstdint>

namespace leaf {

void* Construct_Retreat_Event(void* self);  // 0x140532570

void Clear_Pending_Record_Entry(void* self);  // 0x140565de0, existing native owner.

// Exact raw facade for existing owned 0x1405b0160.
std::int32_t Select_Int_58_Or_118_Entry(void* self, std::uint8_t use_118);

}  // namespace leaf

namespace leaf {bool Object_Has_Owner_Visibility_Flag_AN(void* self,std::int32_t id);}

namespace leaf {bool Object_Has_Visibility_Bit17_AN(void* self,std::int32_t id);}
