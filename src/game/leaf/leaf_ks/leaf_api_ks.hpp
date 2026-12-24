#pragma once
#include <cstdint>
namespace leaf {
std::uintptr_t Connect_Object_And_Children_KS(void* listener, void* object);  // 0x140488890
void Clear_Owned_Name_Map_KS(void* self);  // 0x14048c510
void* Construct_Auto_Resolve_KS(void* self);  // 0x140490de0
bool Remove_Expired_Key_Records_KS(void* self);  // 0x140497bd0
float* Interpolate_Hermite_Anchors_KS(void* self, const void* first, const void* second, float t, float* out, std::uint8_t alternate);  // 0x14049aa40
void Reset_Rotation_Segments_KS(void* self, const float* rotation);  // 0x14049ff50
std::uintptr_t Add_Position_Offset_Key_KS(void* self, float* position, float x, float y, float z, std::uint8_t polar, void* object, std::uint8_t flag, std::uint8_t attached);  // 0x1404ab160
std::uintptr_t Add_Rotation_Offset_Key_KS(void* self, float* position, float x, float y, float z, std::uint8_t polar, void* object, std::uint8_t flag, std::uint8_t attached);  // 0x1404ab350
void Destroy_Nested_Name_Map_KS(void* self);  // 0x1404b12f0
void* Combine_Pointer_Vectors_KS(void* self, void* out);  // 0x1404b81e0
void* Initialize_Transmission_Resources_KS(void* self);  // 0x1404c0420
void* Delete_Registered_Pointer_Array_KS(void* self, std::uint32_t flags);  // 0x1404c4a60
void* Find_Composite_Bucket_Position_KS(void* self, void* out, const void* key, std::uint64_t hash);  // 0x1404d9fc0
bool Find_Global_Name_Int_Value_KS(void* name, std::uint32_t key, std::uint64_t* out);  // 0x1404dd6d0
void* Find_Referenced_List_Member_KS(void* self, void* object, void* value);  // 0x140508f00
void* Build_Uppercase_Name_Index_KS(void* unused, const void* records, std::int32_t bytes);  // 0x140517860
void Sift_Float_Record_Heap_KS(void* records, std::int64_t hole, std::uint64_t count, const void* value);  // 0x140520600
void Destroy_Named_Sound_Owner_KS(void* self);  // 0x140522570
std::uint32_t Collect_Eligible_World_Objects_KS(void* self);  // 0x140534c60
bool Parse_Child_Properties_KS(void* self, void* cursor);  // 0x14054de00
// Existing recovered routines / appended wrappers.
void Resize_Vector3_Vector_CE_Entry(void* self, std::int32_t capacity, bool set_count, bool copy_old);
void Tidy_Two_Game_Strings_JL(void* self);
void Clear_Tree_And_Identity_Owner_KS_Entry(void* self);
void Rotate_Vec2_By_Angle_KS_Entry(float* value, float angle);
void Rotate_Float_Pair_By_Angle_KS_Entry(void* value, float angle);
std::uint32_t Xml_Cursor_Enter_First_Child_KS_Entry(void* self);
std::uint32_t Xml_Cursor_Exit_To_Parent_KS_Entry(void* self);
bool Qword_List_Contains_Entry(void* self, std::uint64_t value);
}
