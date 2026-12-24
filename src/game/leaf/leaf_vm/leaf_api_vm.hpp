#pragma once
#include <cstdint>
namespace leaf {
void Set_Hierarchy_Flag_VM(void* self, std::uint8_t enabled); // 0x140164010
void Destroy_Binary_Index_VM(void* self); // 0x1401a32d0
std::uintptr_t Destroy_Text_Button_VM(void* self); // 0x14034af40
void* Sort_Qword_List_VM(void* first, std::uint64_t count, std::uint8_t predicate); // 0x14048c630
bool Trace_Patch_Tree_VM(void* self, void* node, void* ray, void* hit); // 0x1401b7160
void Collect_Box_Objects_VM(void* self, const void* box, void* output, std::uint8_t contained); // 0x14020fef0
void Print_Lua_Value_A_VM(void* self, std::uint32_t label, void* value); // 0x140738180
void Print_Lua_Value_B_VM(void* self, std::uint32_t label, void* value); // 0x140731810
void Print_Lua_Value_C_VM(void* self, std::uint32_t label, void* value); // 0x14066e530
void Print_Lua_Value_D_VM(void* self, std::uint32_t label, void* value); // 0x1406512c0
void* Construct_Patch_Tree_VM(void* self, const std::int32_t* bounds); // 0x1401ba000
bool Is_Recently_Moving_Hierarchy_VM(void* self); // 0x14039aa60
void Sort_Keyed_Records_VM(void* first, void* last, std::int64_t budget, std::uint8_t unused); // 0x14016e4d0
void Sort_Inspection_Records_VM(void* first, void* last, std::int64_t budget, bool (*compare)(void*, void*)); // 0x14010dcf0
void Sort_Element_Slots_VM(void** first, void** last, std::int64_t budget, std::uint8_t unused); // 0x1401ca5c0
void Parse_Object_Type_Entry_VM(void* self, void* cursor, std::uint8_t flag); // 0x140376f90
void Parse_Text_Crawl_Entry_VM(void* self, void* cursor); // 0x1406b6970
bool Find_Selectable_In_Hierarchy_VM(void* self, void** output); // 0x14038fa20
bool Hierarchy_Contains_Type_VM(void* self, const void* type); // 0x14038fdc0
bool Open_UPnP_Port_VM(void* self, std::uint16_t port, const void* protocol, std::uint8_t retry); // 0x140223eb0
void* Build_Random_Story_Event_VM(void* self, const void* name, std::int32_t chapter); // 0x1404bec90
}
