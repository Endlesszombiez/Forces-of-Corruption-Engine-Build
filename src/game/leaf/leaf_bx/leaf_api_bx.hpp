#pragma once
#include <cstdint>
#include <string>
namespace leaf {
void* Find_Group_For_Object_BX(void* self, void* object); // 0x140426140
std::string* Construct_Behavior_Name_BX(void* self, std::string* output, std::int32_t index, void* type); // 0x14043eaf0
void* Find_Name_Record_String_BX(void* self, const std::string* name); // 0x140407c00
void* Find_Name_Record_BX(void* self, const char* name); // 0x140407e00
void* Resolve_Object_Type_BX(void* self); // 0x1404d3900
void* Rotate_Offset_By_Heading_BX(void* self, void* destination, const void* source); // 0x140559350
std::uint32_t Sum_Histogram_Range_BX(void* self, std::int32_t first, std::int32_t last); // 0x140691250
void* Snapshot_Render_Selection_BX(void* self); // 0x1404acc60
void* Assign_String_Entry_Vector_BX(void* self, const void* source); // 0x1404c4880
float Sum_Clamped_Float_List_BX(void* self); // 0x1404b40b0
}

namespace leaf {
void* Find_Record_By_Id_BX(void* self, std::uint32_t id); // 0x140407db0
}
