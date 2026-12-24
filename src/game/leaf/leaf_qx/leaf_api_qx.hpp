#pragma once
#include <cstdint>
namespace leaf {
std::uintptr_t Invoke_Enabled_Callback_QX(std::uintptr_t second, std::uintptr_t third, std::uintptr_t fourth); // 0x140346e80
bool Parent_Has_Flag2_QX(void* self); // 0x14034f140
bool Render_Target_Recreate_Succeeded_QX(void* self); // 0x140198430
void* Delete_Priority_Record_QX(void*, void* record); // 0x140483e80
void Queue_Global_Rotation_QX(void*, float* position, float duration, float x, float y, float z, std::uint8_t polar, void* identity, std::uint8_t flag, std::uint8_t identityFlag); // 0x14044d0e0
bool Beacon_Child_Lookup_QX(void* self, void* object); // 0x1406474d0
std::uint64_t Steam_User_Identifier_QX(); // 0x14006dd60
void* Pick_Result_Object_QX(void*, void* result, std::uintptr_t third, std::uintptr_t fourth); // 0x1402aca40
float* Forward_Path_Facing_QX(void* self, float* result, void* path, std::uint32_t index, const void* position, std::uintptr_t unused6, std::uintptr_t unused7, std::uint8_t steering); // 0x1405ad380
std::uintptr_t Release_Reference_Holder_QX(void* self, std::uintptr_t second, std::uintptr_t third, std::uintptr_t fourth); // 0x14002de50
std::uintptr_t Activate_Planet_Widget_QX(void* self); // 0x1403ccfc0
void Parse_Float_Setting_QX(void* self, std::int32_t mode, const void* const* input); // 0x140465340
std::uintptr_t Cancel_Deferred_Entry_QX(); // 0x14009aa80
std::uintptr_t Validate_Remove_Corruption_QX(void* self); // 0x1405b17f0
std::uintptr_t Destroy_Element_Range_QX(void*, void* first, void* last); // 0x1401d1f60
void* Construct_Reference_Holder_QX(void* self, void* vtable, void* const* source, std::uintptr_t fourth); // 0x14002de10
void Set_Active_Camera_Position_QX(void*, const float* position, std::uintptr_t third, std::uintptr_t fourth); // 0x14044bac0
std::uintptr_t Connect_Free_Store_QX(void* self, void* object); // 0x140690770
void* Create_Evaluator_Diagnostics_QX(void* self); // 0x14064d5c0
std::uintptr_t Notify_List_Payloads_QX(void* self, std::uintptr_t second, std::uintptr_t third, std::uintptr_t fourth); // 0x1401e1cd0
std::uintptr_t Remove_Global_Pointer_QX(void*, void* pointer); // 0x140531b10
}
