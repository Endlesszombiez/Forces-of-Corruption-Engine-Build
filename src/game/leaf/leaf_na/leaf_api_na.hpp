#pragma once
#include <cstdint>
struct tagRECT;
namespace leaf {
std::uintptr_t End_Tactical_UI_Mode_NA(); // 0x14011e790
std::uint32_t Lock_2D_Texture_NA(void* self, const tagRECT* rectangle, void** out); // 0x14013e3e0
std::int32_t Draw_Indexed_Primitive_NA(std::uint32_t type, std::int32_t base_vertex, std::uint32_t minimum_vertex, std::uint32_t vertex_count, std::uint32_t start_index, std::uint32_t primitive_count); // 0x140177ee0
void* alD3dDepthBuffer_Destroy_NA(void* self); // 0x140198930
void* alD3dTextureCube_Delete_NA(void* self, std::uint32_t flags); // 0x140199400
std::uintptr_t alScene_Update_Renderables_NA(void* self, float delta); // 0x14019a020
void* Initialize_Render_Settings_NA(void* self); // 0x1401a4e30
std::uint32_t Query_Registry_Dword_NA(void* key, const char* name, void* out, std::uint32_t fallback); // 0x1401a7220
std::uint32_t Query_Registry_Block16_NA(void* key, const char* name, void* out, const void* fallback); // 0x1401a7290
std::uint32_t Query_Registry_Dword_Alternate_NA(void* key, const char* name, void* out, std::uint32_t fallback); // 0x1401a7300
void* GUIGadgetTextClass_Clear_NA(void* self); // 0x1401ee2f0
std::uintptr_t GUIGadgetTextClass_Set_Depth_NA(void* self, float depth); // 0x1401ee360
std::uintptr_t GUIGadgetTextClass_Set_Color_NA(void* self, const void* color); // 0x1401ee8e0
std::uint32_t Select_Mode_Value_NA(void* self); // 0x14027bf80
bool Is_Unblocked_Tactical_Owner_NA(void* self); // 0x14028afb0
float GameMode_Fog_Fraction_NA(void* self, void* point); // 0x14035e450
std::uintptr_t GameMode_Decay_Player_Table_NA(void* self, std::int32_t index, void* range); // 0x140365760
std::int32_t Notify_Behaviors_NA(void* self, void* argument); // 0x140390a70
void** Copy_Lua_References_NA(void*, void** first, void** last, void** destination); // 0x1406523a0
bool Query_Planet_Count_A_NA(void* self, void*, double* out); // 0x14065c220
bool Query_Planet_Count_B_NA(void* self, void*, double* out); // 0x14065eab0
void* BombingBlockStatus_Delete_NA(void* self, std::uint32_t flags); // 0x1406e9180
void* TacticalUnitAITargetLocationClass_Delete_NA(void* self, std::uint32_t flags); // 0x140724be0
} // namespace leaf
