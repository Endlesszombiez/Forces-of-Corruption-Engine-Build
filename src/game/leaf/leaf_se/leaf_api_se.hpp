#pragma once
#include <cstdint>
namespace luascript { class GameObjectWrapper; class LuaScriptClass; struct LuaTable; }
namespace leaf {
void* Identity_SE(void* self); // 0x1400225e0
std::uint32_t Compare_Descending_Dword_SE(const void* left, const void* right); // 0x1400f0e80
std::uintptr_t Compile_Effect_File_SE(const char* source, const char* destination); // 0x14013f1c0
std::int32_t Get_Texture_Field_SE(void* self); // 0x14014d2e0
std::uintptr_t Render_Task_Forward_SE(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9); // 0x14015e0b0
std::uintptr_t Set_Render_State_28_SE(std::uint8_t enabled); // 0x140196a40
std::uintptr_t GUI_Frame_Enable_SE(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9); // 0x1401e0000
std::uint32_t Clear_GUI_Links_SE(void* self); // 0x1401e3e90
std::int64_t Set_Float_Channel_SE(void* self, std::int32_t index, float value); // 0x140203c00
std::int32_t Socket_Last_Error_SE(); // 0x140227400
void Set_Word_Value_SE(void* self, std::uint16_t value); // 0x140271320
void* Lookup_Owner_Table_Element_SE(void* self); // 0x140281940
std::uint32_t Release_Adjusted_Reference_SE(void* self); // 0x14034089c
std::uint32_t Get_Low_Flag_SE(const void* self); // 0x14034c370
bool Has_Mask_SE(const void* self, std::uint64_t mask); // 0x1403751e0
std::uintptr_t Update_If_Enabled_SE(void* self); // 0x1403bc7b0
std::uintptr_t Locomotor_Forward_Slot27_SE(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9); // 0x14042d7a0
float Get_Object_Scale_SE(void* unused, const void* object); // 0x140432790
void* Construct_Zero_Dword_SE(void* self); // 0x140490460
void Clear_Global_Hash_Map_SE(); // 0x1404dc5e0
std::uint32_t Schedule_Serviced_AI_SE(void* self); // 0x1404e0180
luascript::LuaTable* Guard_Target_Mode_One_SE(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* parameters); // 0x1405730e0
void* Get_Wrapped_List_SE(const void* self); // 0x14058bb90
std::uintptr_t TaskForce_Forward_Slot41_SE(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9); // 0x1405f9604
std::uintptr_t TaskForce_Forward_Slot31_SE(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9); // 0x1405f9694
std::int64_t Truncate_Double_Value_SE(const void* self); // 0x14065c110
void* Construct_Linked_Owner_SE(void* self, void* owner); // 0x140688700
bool Compare_Descending_Float_SE(const void* left, const void* right); // 0x1406b5f90
bool Has_Nonzero_Count_SE(const void* self); // 0x1406cb910
std::uint32_t Get_Record_Byte_SE(const void* self); // 0x1406cbbe0
void* Delete_Adjusted_Perceptual_Evaluator_SE(void* self, std::uint32_t flags); // 0x1406d7f58
std::uintptr_t Ability_Forward_With_Zero_SE(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9); // 0x1406f0190
}  // namespace leaf
