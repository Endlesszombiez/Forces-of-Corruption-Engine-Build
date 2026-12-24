#pragma once
#include <cstdint>

namespace leaf {
void* Insert_Record40_TE(void* self,void* position,const void* value); // 0x1402983f0
void* Insert_Name_Value_TE(void* self,void* position,const void* value); // 0x1405145e0
void* Insert_Key_Triple_TE(void* self,void* position,const void* value); // 0x14027da40
void* Insert_Qword_TE(void* self,void* position,const void* value); // 0x14016bdd0
void* Insert_Qword_And_Reset_TE(void* self,void* position,const void* value); // 0x1404f99a0
void* Grow_Float_Pairs_TE(void* self,std::uint64_t count); // 0x1405c4480
void Grow_Reference_Lists_TE(void* self,std::uint64_t count,const std::uint8_t* value); // 0x140259cf0
void* Concat_String_TE(void* destination,const void* text,const char* suffix); // 0x1400663e0
void Resize_Record_Pairs_TE(void* self,std::uint64_t count); // 0x14019d130
void Append_Draw_Record_TE(void* self,const float* position,const float* normal,float weight,float extra,float blend); // 0x140199940
std::uintptr_t Append_Named_Value_TE(void* self,void* value); // 0x14051f740
void Resize_Text_Deque_TE(void* self,std::uint64_t count); // 0x140320630
void* Tree_Int_Value_TE(void* self,const std::int32_t* key); // 0x1404682d0
void* Find_Named_Resource_TE(const char* name,std::uint32_t index); // 0x140108430
void Remove_Owner_Callbacks_TE(void* self,void* owner); // 0x14021b050
void Add_Broadcast_Player_TE(void* self,void* player); // 0x1403333e0
void* Find_Broadcast_Player_TE(void* self,const void* address); // 0x140334110
void Draw_Single_Matrix_Mesh_TE(void* self,void* indices,std::uint32_t primitive_count); // 0x1401b4b80
void Position_Campaign_Icons_TE(void* self); // 0x1403e1020
void Add_Owner_Counter_TE(void*,void* owner,std::uint32_t amount); // 0x140445050
std::uint32_t Query_Movement_Mask_TE(void* self,void* target,const float* point); // 0x1405cfba0
std::uint32_t Request_Retreat_TE(void* self,std::int32_t owner,std::uint8_t current); // 0x140340920
void Log_Object_Discovery_TE(void* self,void* discoverer); // 0x1403a0130
void Validate_Despawn_Ability_TE(void* self); // 0x1405b40f0
std::uint32_t Begin_D3d_Effect_TE(void* self,void* context_a,void* context_b); // 0x1401ae470
void Unselect_Campaign_Components_TE(void* self); // 0x1403ccd40
float Jetpack_Movement_Speed_TE(void* self); // 0x140640c00
std::uintptr_t Notify_Global_Receiver_TE(std::uintptr_t,std::uintptr_t,std::uintptr_t pass_r8,std::uintptr_t pass_r9); // 0x140252a00
} // namespace leaf
