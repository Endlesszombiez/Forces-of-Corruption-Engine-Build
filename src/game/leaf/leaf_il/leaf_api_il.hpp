#include <cstdint>
#pragma once

// Entry points used by leaf_il. Clear_Owned_Entry_Pointers is defined in
// leaf_gc (0x140679fa0). Delete_Elements_And_Clear_0x30_Entry forwards to
// the anonymous-namespace routine at 0x1405d7a50 in leaf_ab.cpp (its
// one-line entry point is appended at the end of that file).

namespace leaf {
void* Relocate_String_Pairs_IL(void* first,void* last,void* dest) noexcept; // 0x140515990
void* Relocate_Name_Pairs_IL(void* first,void* last,void* dest); // 0x1405158f0
void Clear_Owned_Entry_Pointers(void* self);            // 0x140679fa0
void Delete_Elements_And_Clear_0x30_Entry(void* self);  // 0x1405d7a50
}  // namespace leaf

namespace leaf {void Replace_Weighted_Record_Storage_IL(void*,void*,std::uint64_t,std::uint64_t);}

namespace leaf {void* Append_Pair16_IL(void* list,const void* value);}

namespace leaf {void Clear_String_Int_List_IL(void*);void Destroy_String_Int_List_IL(void*);}

namespace leaf {
// Original5594c0;destroy old live elements/storage then adopt new buffer.
void* Replace_Locomotor_Buffer_IL(void*,void*,std::uint64_t,std::uint64_t);
}
