#pragma once
#include <cstdint>
namespace leaf {
void* Insert_Qword_SV(void* self,void* position,const void* value); // 0x14001ded0
void* Insert_Reference_SV(void* self,void* position,const void* value); // 0x140045680
void* Concatenate_Moved_Strings_SV(void* output,std::uintptr_t,void* left,void* right); // 0x140058010
void* Grow_Wide_Insert_Fill_SV(void* self,std::uint64_t extra,std::uintptr_t,std::uint64_t position,std::uint64_t count,std::uint16_t value); // 0x14007f480
void* Grow_Zero_Qwords_SV(void* self,std::uint64_t count); // 0x14016e0d0
void* Grow_Zero_Pairs_SV(void* self,std::uint64_t count); // 0x1406a8d80
void Resize_Named_Values_SV(void* self,std::uint64_t count); // 0x14051fa70
void Resize_Triple_Vectors_SV(void* self,std::uint64_t count); // 0x1406599b0
void Resize_Reference_Pairs_SV(void* self,std::uint64_t count); // 0x140104a20
void Resize_Uninitialized_Triples_SV(void* self,std::uint64_t count); // 0x140141700
void* Append_Named_Value_SV(void* self,const void* value); // 0x14051f920
void* Find_Or_Insert_Int_SV(void* self,const std::int32_t* key); // 0x1405d8f20
void* Find_Or_Insert_Qword_SV(void* self,const std::uint64_t* key); // 0x1403c5e10
void Clear_Raster_Dialogs_SV(void* self); // 0x1401c8070
void* Spawn_Template_SV(void* self,const float* position,const float* corners,void* name,std::uint8_t flag); // 0x140481ce0
std::uint32_t Skip_Xml_Comment_SV(void* self); // 0x140239fa0
std::int32_t Count_Players_In_Game_SV(void* self,void* name); // 0x1403356e0
void Shutdown_Broadcaster_SV(void* self); // 0x14033a200
bool Has_Mode_Pair_Key_SV(void* self,void* key,void* value); // 0x140374330
void Validate_Activation_Ranges_SV(void* self); // 0x1407146f0
void Validate_Political_Change_SV(void* self); // 0x14070e2b0
void Validate_Retreat_Mitigation_SV(void* self); // 0x14070db00
std::uintptr_t Refresh_Selection_Components_SV(void* self,std::uintptr_t pass_rdx,std::uintptr_t pass_r8,std::uintptr_t pass_r9); // 0x140301120
void Grow_Triple_Storage_SV(void* self,std::uint64_t count); // 0x1403bcbd0
void* Insert_Goal_Record_SV(void* self,void* position,void* value); // 0x1406bdc90
void Initialize_Component_Quads_SV(void* self,void* context); // 0x140353ae0
std::uintptr_t Draw_Buffer_Primitive_SV(std::int32_t vertex,std::uint32_t first,std::int32_t indices,std::uint32_t start,std::uint32_t vertices,std::uint32_t primitives,std::int32_t kind,std::uint32_t effect,std::int32_t alternate,std::int32_t cull); // 0x140180a40
} // namespace leaf
