#pragma once
#include <cstdint>
class ChunkWriterClass;
namespace leaf {
void Set_Mode_Request_PZ(void* self, void* source, std::uint32_t options, std::int32_t command, std::uint32_t mode, float duration); // 0x140035e40
void Set_Global_Mode_Request_PZ(void* source, std::uint32_t options, std::int32_t command, std::uint32_t mode, float duration); // 0x140037940
std::uintptr_t Remove_Global_Mode_Object_PZ(void* object); // 0x140037d20
std::uint32_t Shutdown_Render_Resources_PZ(); // 0x14017a440
void Emit_Enabled_Ribbons_PZ(void* self, void* argument, const void* position); // 0x140191ee0
void Move_Record84_Range_PZ(void* self, std::int32_t destination, std::int32_t source, std::int32_t count); // 0x1404a8980
void* Collect_Unflagged_Object_Ids_PZ(void* self); // 0x140512d50
void* Build_Type_Name_Indexes_PZ(void* self); // 0x140515ee0
std::uint8_t Save_Properties_PZ(void* self, ChunkWriterClass* writer); // 0x1402cfaf0
bool Save_Particle_Source_PZ(void* self, ChunkWriterClass* writer); // 0x14015ed60
void Transform_Direction_Tables_PZ(void* self, float* const* matrix); // 0x140169d30
void* Nearest_Eligible_To_Centroid_PZ(void* self, float* output); // 0x14041a9b0
bool Compare_Projected_Selections_PZ(void* first, void* second); // 0x14043b110
bool Start_Camera_Target_Track_PZ(void* self, void* target, const std::uint32_t* position, const std::uint32_t* rotation); // 0x1404a5d20
bool Evaluate_Movement_Collision_PZ(void* self, const void* from, const void* to, void* query, std::int32_t check, std::uintptr_t unused, void* output); // 0x14067a3d0
std::uint32_t Classify_Parent_Offset_Move_PZ(void* self); // 0x14062bbf0
std::uint8_t Save_Scene_Records_PZ(void* self, ChunkWriterClass* writer); // 0x140275830
void* Partition_Keyed_Records_PZ(void* output, void* begin, void* end, std::uint8_t unused); // 0x14016cef0
std::uint8_t Save_Nested_Collections_PZ(void* self, ChunkWriterClass* writer); // 0x140658f20
std::uint8_t Save_Configuration_PZ(void* self, ChunkWriterClass* writer); // 0x140448ed0
std::uint8_t Save_Object_State_PZ(void* self, ChunkWriterClass* writer); // 0x1406c32f0
std::uint8_t Save_Selection_PZ(void* self, ChunkWriterClass* writer); // 0x140422200
bool Save_Manager_State_PZ(void* self, ChunkWriterClass* writer, std::uint8_t flag); // 0x140286760
}
