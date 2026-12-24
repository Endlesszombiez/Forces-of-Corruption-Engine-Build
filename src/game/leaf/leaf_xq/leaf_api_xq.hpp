#pragma once
#include <cstdint>
namespace leaf {
void* Construct_Dynamic_Transform_XQ(void* self); // 0x140564c20
void Append_Global_Record_XQ(void* source); // 0x14022e710
std::uint32_t Allocate_Callback_Slot_XQ(void* self, void* target, void* callback); // 0x14053b810
void* Copy_And_Sample_Curve_XQ(void* self, void* output, void* source); // 0x14016f0d0
void Update_List_Scrollbar_XQ(void* self, void* comparator, std::uint8_t update); // 0x1401d1c90
bool Initialize_Attacker_Camera_XQ(void* self, void* target, void* options); // 0x1404a5990
void* Create_Target_Location_Wrapper_XQ(std::uint32_t type); // 0x14060e240
void* Construct_Story_Event_Wrapper_XQ(void* self); // 0x14073dc80
void Load_Effect_Vector_Parameter_XQ(void* self, void* reader); // 0x14018c390
void Insert_Named_Configuration_XQ(void* self, const char* name, const void* configuration); // 0x140260a00
void* Construct_Task_Force_XQ(void* self); // 0x1405f8760
bool Initialize_Planet_Evaluators_XQ(void* self); // 0x14065f7b0
void Update_Object_Visibility_Radius_XQ(void* self, std::int32_t player, void* object, std::uintptr_t arg, std::uint8_t force); // 0x14035d1b0
void Load_Lua_Source_Lines_XQ(void* self); // 0x1405fb880
std::uint32_t Load_Environment_Lighting_XQ(void* self, void* reader); // 0x1402734c0
void Enumerate_Save_Metadata_XQ(void* self); // 0x140053c10
}
