#pragma once
#include <cstdint>
namespace leaf {
void* Insert_Persistent_Units_QP(void* self,void* result,const void* key); // 0x140045af0
void Destroy_Message_Owner_QP(void* self); // 0x140049080
void* Find_Containing_Quad_QP(void* self,const float* point); // 0x140137130
std::uint32_t Update_Camera_Frusta_QP(void* self); // 0x1401417c0
std::uint32_t Set_Square_Render_Target_QP(void* self,std::uint32_t size,std::uint32_t format); // 0x1401981e0
void Destroy_Gadget_Text_QP(void* self); // 0x1401ede60
std::uintptr_t Attach_Signal_If_Present_QP(void*,void* generator,void* listener,std::int32_t key); // 0x140220e90
void Destroy_Record_Map_Owner_QP(void* self); // 0x140229970
void* Insert_Identity_Zero_QP(void* self,void* output,const void* key); // 0x14022b3f0
void Invert_Matrix_QP(const void* input,void* output); // 0x1402324a0
void* Construct_UInt_Conversion_QP(void* self,const void* name); // 0x14023ae90
void* Insert_Signed_Zero_QP(void* self,void* result,const void* key); // 0x140253fe0
void Register_Deferred_Pair_QP(void* self); // 0x140258fa0
bool Destroy_Fill_Rect_QP(void* self); // 0x140268290
void* Insert_Identity_Tree_QP(void* self,void* result,const void* key); // 0x14027dc60
bool Append_Position_Record_QP(void* self,std::int32_t id,void* object,std::uint32_t value,const std::uint32_t* first,const std::uint32_t* second,std::uint8_t a,std::uint8_t b,std::uint8_t c); // 0x1402bd230
void Forward_Movement_QP(void* self,float* position,float duration,float x,float y,float z,std::uint8_t polar,void* identity,std::uint8_t flag,std::uint8_t identityFlag); // 0x1402cdb60
void Forward_Rotation_QP(void* self,float* position,float duration,float x,float y,float z,std::uint8_t polar,void* identity,std::uint8_t flag,std::uint8_t identityFlag); // 0x1402cdb80
std::uintptr_t Render_Preview_If_Active_QP(void* self); // 0x1403010d0
void* Insert_Unsigned_Zero_QP(void* self,void* result,const void* key); // 0x140325750
std::uintptr_t Command_Map_Button_One_QP(); // 0x140346850
std::uintptr_t Command_Map_Button_Zero_QP(); // 0x1403468a0
bool Position_Beside_Other_Faction_QP(void* self,float* output); // 0x14042a4f0
std::uintptr_t Forward_Global_Position_Key_QP(void*,float* position,float x,float y,float z,std::uint8_t polar,void* object,std::uint8_t flag,std::uint8_t attached); // 0x14044c9f0
} // namespace leaf

namespace leaf {void Install_Persistent_Units_Vector_QP(void*) noexcept;}
