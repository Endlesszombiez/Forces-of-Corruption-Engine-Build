#pragma once
// Leaf routines in group leaf_t that other recovered code calls directly.
// The object parameter is untyped; the definition casts to its own partial
// layout struct (see leaf_t.cpp). The original name is unknown.
#include <cstdint>

namespace leaf {

// Returns the byte at owner+0xe0+index for index 0..0xc, or 1 for larger
// indices (the original returns al = 1 there).
std::uint32_t Byte_Table_Lookup_Or_One(void* owner, std::uint32_t index);  // 0x140565970

}  // namespace leaf

namespace leaf {
void* Vector52_Last_Tail_Or_Global(void* self); // 0x14054f570
}

namespace leaf {
// Original5c89d0;copy0x48 query fields while preserving destination+3c padding.
void* Copy_Ellipse_Query_Record_T(void* destination,const void* source);
}

namespace leaf {
// Original5c46a0;copy path into owned0x80 cursor prefix and size sample storage.
void* Construct_Path_Cursor_T(void* self,const void* source);
}
