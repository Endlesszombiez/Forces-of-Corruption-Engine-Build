#pragma once
#include <cstdint>
namespace leaf {
std::uintptr_t Initialize_Scene_RH(void* self,std::uint8_t reuse); // 0x1403564e0
void Remove_Owner_References_RH(void* self,void* owner); // 0x14058a180
std::uint32_t Set_Camera_Transform_RH(void* self,const void* matrix); // 0x140261c20
void* GUIGadgetCheckboxClass_Delete_RH(void* self,std::uint32_t flags); // 0x1401f0640
void* Clear_String_Settings_RH(void* self); // 0x1404674c0
bool Retry_Variant_Query_RH(void*,void* receiver,void* key,void* variant); // 0x140225450
std::uint32_t Insert_Resolved_Pointer_RH(void* self,std::int32_t key,void* name); // 0x1405b4230
void Destroy_Text_Record_RH(void* self); // 0x1400ccae0
void Apply_Planet_Label_Color_RH(void* self,void* label,std::uint8_t white); // 0x1403fd890
float Modified_Object_Value_RH(void* self); // 0x1403857d0
void Set_Steam_Wide_Attribute_RH(void*,void* key,const void* name,const void* value); // 0x14006d700
std::uintptr_t Enable_Matching_Render_Record_RH(void* self,void* object,void* type); // 0x1403d2410
float Modified_Player_Value_RH(void* self,void* player); // 0x1403725f0
void* Clear_Render_Records_RH(void* self); // 0x140049290
std::uintptr_t Tidy_Reference_Records_RH(void* self); // 0x1402da9f0
float Blended_Mask_Value_RH(void* self,std::uint64_t mask,std::uint32_t key,void* object); // 0x1403747c0
float Blended_Type_Value_RH(void* self,std::uint64_t mask,std::uint32_t key,void* object); // 0x14053ff30
void* LineSubClass_Delete_RH(void* self,std::uint32_t flags); // 0x14037e560
void Detach_Player_Membership_RH(void* self,void* object,std::int32_t index,std::uint8_t notify); // 0x1402a6430
void Clear_Global_Render_Objects_RH(); // 0x14044e400
std::uintptr_t Reset_Tracked_Object_RH(void* self,void* object,void* value); // 0x1404d6300
void Accumulate_Object_Time_RH(void* self,float delta,void* object); // 0x14058bc70
void* InstantiatedGoalClass_Construct_RH(void* self,void* owner,void* goal,void* source); // 0x140691710
void Drain_Event_Queue_RH(void* self); // 0x1403b08c0
}
