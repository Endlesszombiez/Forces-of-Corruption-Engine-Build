#pragma once
#include <cstdint>
class ChunkWriterClass;
namespace leaf {
bool Is_Special_Render_Mode_CO(std::int32_t mode); // 0x14027b670
void Snap_Position_To_Cell_CO(void* self, float* position, float width, float height); // 0x14030f0c0
void Add_Unique_Registry_Object_CO(void* self, void* object); // 0x14027f2d0
void Query_Texture_Region_CO(const char* name, float* first, float* second, float* third, float* fourth); // 0x14034c460
bool Objects_Have_Related_Handles_CO(void* context, void* first, void* second); // 0x1402440b0
bool Change_UI_Selection_CO(void* self, void* selected); // 0x140305fd0
void Select_Random_Environment_CO(void* self); // 0x140277030
void* Select_Type_Icon_CO(void* type, void* object); // 0x1403738b0
std::uint8_t Save_Reference_Collection_CO(void* self, ChunkWriterClass* writer); // 0x140221010
std::uint8_t Save_Timed_Record_CO(void* self, ChunkWriterClass* writer); // 0x1402864e0
void* Find_Named_Action_CO(void* self, const char* name); // 0x1402f5bf0
void Dispatch_Named_Action_CO(void* self, const char* name, std::uint8_t flag, float value, std::uint32_t flags, const char* text); // 0x1402f5370
bool Intersect_Plane_Line_CO(const float* plane, const float* start, const float* end, float* result, float* fraction); // 0x140233de0
}
