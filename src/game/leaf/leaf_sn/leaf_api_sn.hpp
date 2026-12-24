#pragma once
#include <cstdint>
namespace leaf {
void* Delete_Scene_Subobject_SN(void* self, std::uint32_t flags); // 0x14019a308
std::uint64_t Find_Child_Identity_SN(void* self, std::uint64_t key); // 0x1406b8fd0
void Submit_Special_Ability_SN(void* self); // 0x1403cd300
bool Read_Steam_Storage_SN(void* self, const void* data, std::uint32_t length, std::uint64_t* size, void* identity); // 0x14006bf20
void* Grow_String_Preserving_Terminator_SN(void* self, std::uint64_t extra); // 0x140530850
void Grow_Zero_Records44_SN(void* self, std::uint64_t size); // 0x14015d120
}
namespace leaf {
void* Insert_Record44_Reallocate_SN(void* self, const void* position, const void* value); // 0x14015ce30
void Reset_Reference_Vector_Capacity_SN(void* self, std::uint64_t requested); // 0x1403795b0
void Assign_Triples_SN(void* self, const void* first, const void* last); // 0x14040abe0
bool Accumulate_Category_Type_Values_SN(void* self, void* table, double* result, std::uint8_t desired); // 0x1406d4180
}
namespace leaf {
void Process_Remove_Breakpoint_Request_SN(void* unused, void* unused2, void* stream); // 0x14024ed30
void Destroy_Dialog_And_Notify_SN(void* unused, void* dialog); // 0x1401c1380
void Set_Ice_Shader_Parameters_SN(void* self, void* context); // 0x140193b40
void* Insert_Record40_Reallocate_SN(void* self, const void* position, const void* value); // 0x14051fd80
}
namespace leaf {
void Insert_Dword_Range_SN(void* self, void* position, const void* first, const void* last); // 0x1406bde90
bool Can_Execute_Queued_Ability_SN(void* self); // 0x140568e60
void Restore_Object_Effect_SN(void* self, void* object, void* source); // 0x14048e9e0
void Listen_To_Scoring_Object_SN(void* self, void* object); // 0x140486490
}
namespace leaf {
void* Insert_String_Key_Reallocate_SN(void* self, void* position, void* value); // 0x1405a5df0
void* Insert_Triple_Reallocate_SN(void* self, void* position, const void* value); // 0x1402c2da0
void Read_Special_Ability_XML_SN(void* self, void* cursor); // 0x1405659c0
}
namespace leaf {
void Grow_Intrusive_Pointer_Vector_SN(void* self, std::uint64_t size); // 0x140688220
void Parse_Wide_Table_Field_SN(void* unused, const wchar_t* text, std::int32_t length, std::int32_t* index, void* result, std::uint8_t* newline, std::uint8_t* quoted); // 0x1401fc830
bool Queue_Permanent_Effect_SN(void* self, void* object, void* source); // 0x14070d120
}
namespace leaf {
void Draw_Material_Batch_SN(void* self, void* batch); // 0x1401b9430
void Set_Local_Ability_Autofire_SN(std::uint8_t enabled); // 0x1400a2d50
}
namespace leaf {
void Reorder_Gui_Indices_SN(void* self, std::int32_t index, std::int32_t count, void* selected); // 0x1403cbbf0
}
namespace leaf {
float* Find_Directional_Safe_Position_SN(void* self, float* output); // 0x14073a140
}
namespace leaf {
void* Pick_Nearest_Render_Object_SN(void* self, float x, float y, void* camera, bool (*filter)(void*), void** detail); // 0x140267070
}
namespace leaf {
void Update_Tether_Render_SN(void* self, void* target); // 0x140435c30
}
namespace leaf {
void Initialize_Mouse_Cursors_SN(void* self); // 0x1402625a0
}
namespace leaf {
void Refresh_Object_Markers_SN(void* self); // 0x1403d93f0
}
namespace leaf {
float* Find_Valid_Placement_SN(void*, float* output, void* player, const float* center, float range, void* argument, std::uint8_t around_objects); // 0x14069fc40
}
namespace leaf {
void Share_Three_Team_Credits_SN(void* self); // 0x1403615d0
}
