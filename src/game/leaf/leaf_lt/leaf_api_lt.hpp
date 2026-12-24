#pragma once
#include <cstdint>

namespace leaf {
void* Destroy_Al_Blob_LT(void* self); // 0x14013a3c0
void Destroy_Text_List_LT(void* self); // 0x1401c0640
void* Reset_File_State_LT(void* self); // 0x1401e3ed0
void Delete_Named_Node_LT(void* unused, void* node); // 0x14021b3a0
void* Construct_Signal_Dispatcher_LT(void* self); // 0x140221820
void Destroy_Owned_Maps_LT(void* self); // 0x14022b6f0
void* Construct_List_State_LT(void* self); // 0x14022c3f0
void Destroy_List_State_LT(void* self); // 0x14022c470
void* Construct_File_Record_LT(void* self, std::uint64_t owner, std::uint64_t context); // 0x14022eca0
void* Construct_Spline_LT(void* self); // 0x14022fa30
std::uint64_t Find_Global_Named_Value_LT(const void* key); // 0x14023b030
void Destroy_Packet_LT(void* self); // 0x14023bd70
bool Packet_Stream_Matches_LT(void* self); // 0x14023d950
void* Make_Lua_Closure_Value_LT(void* self, std::uint32_t index); // 0x1402456a0
void* Destroy_Lua_User_Var_LT(void* self); // 0x140249eb0
void Ensure_Global_List_LT(); // 0x14024aab0
void Destroy_Keyed_Text_Range_LT(void* first, void* last); // 0x14024c630
void Ensure_Global_Map_A_LT(); // 0x140258550
void Ensure_Global_Map_B_LT(); // 0x140259560
void Clear_Global_Tree_LT(); // 0x14025fa40
void* Allocate_Vector32_LT(void* self, std::uint64_t count); // 0x14025fdf0
void* Destroy_Camera_LT(void* self); // 0x140261530
void* Construct_Scene_LT(void* self); // 0x1402668c0
}
