#pragma once
#include <cstdint>
namespace leaf_ea {
// Original537ab0: update values; unlink/free null nodes with live head reload.
void Notify_Or_Erase_Null_Entries(void* self,std::int32_t arg);
// 0x140537190: truncate IDs and mark dirty only when the nonzero key matches.
void Clear_Id_Vector_If_Key_Matches(void* self,std::uintptr_t key);
}

namespace leaf_ea {
void Ensure_Entry_Then_Apply_Mask(void* self,const void* object,std::int32_t index);
bool Get_Last_Id_For_Object(void* self,const void* object,std::int32_t* out);
}
