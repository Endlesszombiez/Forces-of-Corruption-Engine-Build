#pragma once
#include <cstddef>
#include <cstdint>
namespace leaf {
bool Flush_Resource_References_PB(void* self); // 0x140041680
void* Create_Embedded_Texture_PB(); // 0x140186210
bool Load_Texture_Resource_PB(void* self, const char* name, std::int32_t kind, std::uint8_t option); // 0x1401864f0
void* Ensure_Render_Target_PB(void* self); // 0x140193e70
std::size_t Create_Path_Prefixes_PB(const char* name); // 0x1401be150
std::uintptr_t GUIGadgetComboboxClass_Reset_Colors_PB(void* self); // 0x1401e83b0
void* GUIGadgetPushbuttonClass_Construct_PB(void* self); // 0x1401ee950
std::size_t Create_Path_All_PB(const char* name); // 0x140216500
bool Select_Animation_PB(void* self, std::int32_t group, std::uint32_t index, float rate); // 0x140265be0
std::uintptr_t Set_Renderable_Scale_PB(void* self, float scale); // 0x140265d80
void* Create_Texture_Rect_From_Name_PB(const char* name); // 0x14044d860
void* Create_Evaluator_By_Kind_PB(std::uint32_t kind, void* value); // 0x14064d610
void* Move_Lua_Thread_Record_PB(void* self, void* source); // 0x140242aa0
std::int32_t Player_Population_Limit_PB(void* self, std::int32_t index); // 0x1402ac5c0
bool Can_Affect_Contained_Object_PB(void* unused, void* container, void* target); // 0x1402e5eb0
bool Get_Ability_Recharge_PB(void* unused, void* object, std::int32_t index, void* output); // 0x1402f9870
std::uintptr_t Disconnect_Garrison_Target_PB(void* self); // 0x140443560
std::uint32_t Sum_List_Object_Values_PB(void* self); // 0x1404d3990
bool Recovery_Cost_Fits_PB(void* self, void* target); // 0x140569000
std::uintptr_t Refresh_Targeting_Target_PB(void* self); // 0x140565e50
}

namespace leaf {void Bind_Gadget_Production_Sound_PB();}
