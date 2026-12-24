#pragma once
#include <cstdint>
namespace leaf {
void* Insert_Name_File_NZ(void* self, void* output, void* value); // 0x1402153b0
void Clear_Lua_Name_Table_NZ(void* self); // 0x140257500
void Post_Unit_Moved_Events_NZ(void* self, void* units, const void* position); // 0x14032ea20
void* Insert_Integer_Rect_NZ(void* self, void* output, const void* value); // 0x1404387d0
void* Insert_Identity_String_NZ(void* self, void* output, const void* value); // 0x14046a810
void* Insert_Unsigned_Zero_NZ(void* self, void* output, const void* value); // 0x14048b010
void* Insert_Name_Map_Move_NZ(void* self, void* output, void* value); // 0x1404da9a0
std::uint32_t Load_Dword_List_Entry_NZ(void* self, void* stream); // 0x14055ee30
bool Compute_Turn_Tangent_NZ(void* self, const float* position, float heading, float* result, float* facing, float* duration); // 0x1405997a0
void Consume_Effect_Balance_NZ(void* unused, float* amount, void* object, void* balances, std::int32_t index, void* weights, std::int32_t type); // 0x14060ad90
void Apply_Thrust_And_Damping_NZ(void* unused, void* object, void* state); // 0x1406224b0
void* Insert_Integer_Two_Rects_NZ(void* self, void* output, const void* value); // 0x140673720
void Add_Player_Credits_By_Mode_NZ(void* self, float amount); // 0x140694ba0
void* Insert_Identity_Byte_NZ(void* self, void* output, const void* value); // 0x1406b78f0
void* Insert_Identity_Pair_NZ(void* self, void* output, const void* value); // 0x140721060
}
