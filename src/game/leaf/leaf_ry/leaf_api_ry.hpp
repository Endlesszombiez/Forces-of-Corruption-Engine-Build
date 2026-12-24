#pragma once
#include <cstdint>

namespace leaf {
void Throw_Invalid_Vector_Subscript_RY(); // 0x140025860
void Stage_Light_Context_RY(const void* self); // 0x14013d890
std::uintptr_t Set_Render_Option_RY(std::uint32_t value); // 0x140177ff0
void* Get_Global_Table_Entry_RY(std::int32_t index); // 0x14017c4f0
std::uint32_t Return_Zero_RY(); // 0x14018d9d0
std::uintptr_t Set_Shader_Float_RY(void* self, const char* name, float value); // 0x1401b0220
void* Pop_Free_Node_RY(void* self); // 0x1401b4940
void* Get_Optional_Global_Text_RY(); // 0x1401d2fc0
std::uint32_t Hash_Six_Byte_Key_RY(const void* self); // 0x140202500
std::int64_t Float_Range_Array_Index_RY(void* self, float value, std::int32_t index); // 0x14023bbd0
std::uintptr_t Invoke_Create_Thread_RY(void* self, void* script, void* arguments, std::uintptr_t pass_r9); // 0x140254a14
void Ignore_Callback_Arguments_RY(const char*, const char*, const char*); // 0x140254b20
bool Camera_Pixel_Ray_RY(void* self, std::int32_t x, std::int32_t y, float* origin, float* direction); // 0x140261a70
bool Is_Current_At_End_RY(const void* self); // 0x1402787c0
void Set_Two_Ids_And_Weight_RY(void* self, std::uint32_t first, std::uint32_t second, float weight); // 0x14028bbf0
void Set_Changed_Value_RY(void* self, std::uint32_t value); // 0x14028d930
std::uint32_t Set_Camera_Track_Destination_RY(void* self, float* target, float speed, void* object); // 0x1402cd860
void* Get_Behavior_Record_RY(void*, void* object); // 0x1403f94e0
void Set_Triple_RY(void* self, std::uint32_t x, std::uint32_t y, std::uint32_t z); // 0x140430910
void Reset_Pending_State_RY(void* self); // 0x14044aed0
float Random_Stored_Range_RY(const void* self); // 0x14048d310
bool Compare_Record_Order_RY(void*, const void* first, const void* second); // 0x1404d2940
void Detach_Embedded_Cell_RY(void* self, void* owner); // 0x1404f9d40
void Ensure_Object_Subrecord_RY(void*, void* object); // 0x140569ee0
void Flush_Deferred_Maps_RY(void* self); // 0x140584860
std::uintptr_t TaskForce_Command_35_RY(void* self, void* script, void* arguments, std::uintptr_t pass_r9); // 0x1405f95bc
std::uintptr_t TaskForce_Command_25_RY(void* self, void* script, void* arguments, std::uintptr_t pass_r9); // 0x1405f964c
bool Is_Before_Global_Generation_RY(const void* self); // 0x140679740
void Parse_Text_Crawl_If_Present_RY(void* self, void* entry); // 0x1406b6960
void* Destroy_Force_Lightning_Subobject_RY(void* self, std::uint32_t flags); // 0x1406fcbb4
void* Reset_Instantiation_Marshaller_RY(void* self); // 0x14072aa70
std::uintptr_t Fixup_Virtual_Pointer_RY(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9); // 0x14072c2f0
std::uintptr_t Evaluate_Location_Enabled_RY(void* self, void* context, void* result); // 0x14072de70
} // namespace leaf
