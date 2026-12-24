#pragma once
#include <cstdint>
namespace leaf {
std::uintptr_t Clear_Draw_Queue_OE(void* self); // 0x140049350
std::uint32_t alParticleGroup_Copy_Parent_Transform_OE(void* self); // 0x140173900
std::int32_t Find_Vertex_Type_Name_OE(const char* name); // 0x14017c3d0
void* alD3dEffect_Delete_EffectTex_OE(void* self, std::uint32_t flags); // 0x1401b1370
void Set_File_Cache_Enabled_OE(std::uint8_t enabled); // 0x140215250
void Close_All_Audio_Streams_OE(void* self); // 0x14022c8e0
void Copy_Script_Record_Range_OE(void*, void* begin, void* end, void* destination); // 0x140248de0
void Clear_Record16_Array_OE(void* self); // 0x1402932d0
void TacticalCameraControllerClass_Reset_OE(void* self); // 0x1402ce460
void* Construct_Blip_Array_OE(void* self, std::uint8_t heap, std::int32_t capacity); // 0x1402d96f0
void Clear_SFX_Reference_Array_OE(void* self); // 0x14033e080
void Update_Retry_Timer_OE(void* self, std::int32_t tick); // 0x140344670
void Remove_Radar_Entry_OE(void* self, void* entry); // 0x140358630
void Reset_Display_Settings_OE(void* self); // 0x1404456f0
void* AIFreeStoreClass_Destroy_OE(void* self); // 0x1404d2780
void Destroy_Persistent_Unit_Nodes_OE(void*, void* range); // 0x1404f2d80
bool Query_Targeting_Segment_OE(void* position, void* object, void* target, std::uintptr_t context, const void* offset); // 0x1405672b0
std::uintptr_t Destroy_Wide_Converter_OE(void* self); // 0x140570330
void* GameObjectWrapper_Delete_OE(void* self, std::uint32_t flags); // 0x140570460
void* GalacticPlayerPerceptualEvaluatorClass_Create_OE(void* player, void* owner); // 0x140666850
}
