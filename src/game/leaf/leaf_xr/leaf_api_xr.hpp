#pragma once
#include <cstdint>
namespace leaf {
void Update_Text_Cursor_XR(void* self); // 0x14007ee00
void Read_Texture_Pixel_XR(void* self, std::uint32_t x, std::uint32_t y, std::uint32_t* output); // 0x14013e4f0
void Swap_Selected_Item_Order_XR(void* self, std::int32_t id); // 0x140173000
void* Copy_Object_Key_Owner_XR(void* self, const void* source); // 0x140084e60
void Process_Sorted_Object_Keys_XR(void* self, void* context); // 0x1401b03e0
bool Insert_Position_Pair_XR(void* self, const std::uint64_t* first, const std::uint64_t* second, float value); // 0x1405a3f70
void Commit_Reference_Tree_XR(); // 0x140176920
std::uint64_t Draw_Sorted_Entries_XR(void* self,void* list); // 0x140181800
std::uint32_t Load_Saved_Records_XR(void* self,void* reader); // 0x14055c790
void Write_Bounds_Edges_XR(const void* self,void* output); // 0x1401a6390
void Capture_Lua_Callstack_XR(void* state,void* output,std::uint8_t useCurrentLine); // 0x140253700
void Update_Collision_Object_List_XR(void* self); // 0x14050a780
void Recompute_Directional_Firepower_XR(void* self); // 0x1404f4c60
void Handle_Game_Options_XR(void* message); // 0x1400a0f30
bool Sample_Cubic_Spline_XR(void* self,std::int32_t spacing,std::uint8_t tangents); // 0x14022ffc0
std::uint32_t Parse_Task_Force_Entry_XR(void* self,const void* input); // 0x14066fcc0
}
