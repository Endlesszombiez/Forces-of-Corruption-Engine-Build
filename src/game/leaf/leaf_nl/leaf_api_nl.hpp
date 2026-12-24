#pragma once
#include <cstdint>
namespace leaf {
bool Handle_Mode_Key_NL(void* self, std::int32_t key); // 0x140033460
void Update_UV_Animation_NL(void* self); // 0x1401540f0
std::uintptr_t Set_Viewport_Corners_NL(void* self, const float* a, const float* b, const float* c, const float* d); // 0x14026a310
void* Copy_Reference_Records_NL(void* unused, void* begin, void* end, void* destination); // 0x140355240
void Add_Pathfinder_Record_NL(void* self, const void* position, float cost); // 0x14059ea90
void Destroy_Named_Reference_NL(void* self); // 0x1405eb6c0
bool Lookup_Lua_Dword_NL(void* self, std::uint32_t key, std::uint32_t* result); // 0x1405f3f00
bool Lookup_Lua_Number_Bits_NL(void* self, std::uint32_t key, std::uint64_t* result); // 0x1405f3ff0
bool Lookup_Lua_Pointer_Bits_NL(void* self, std::uint32_t key, std::uint64_t* result); // 0x1405f4780
void** Lookup_Reference_Element_NL(void* self, void** result, std::uint32_t key, std::uint32_t index); // 0x140721d90
void* Copy_Owned_Record_NL(void* destination, const void* source); // 0x1407293e0
void* Get_Particle_Transform_NL(void* self, void* result); // 0x140175e40
std::uint32_t Query_Renderable_Objects_NL(void* unused, void* partition, void* query); // 0x1401b4010
std::uint32_t Choose_Unused_Object_Mode_NL(void* unused, void* owner, void* object, std::uint32_t preferred); // 0x1403f7d70
void* Create_Named_Behavior_NL(void* name); // 0x1404c3520
std::uint32_t Read_Named_Reference_NL(void* unused, void* stream, void* name, void** reference, void* value); // 0x140589c80
void Set_Listbox_Scroll_Fraction_NL(void* self, float fraction); // 0x1401d00b0
std::uintptr_t Update_Station_Rotation_NL(void* self, float delta, std::uint8_t force); // 0x1403e7840
std::uintptr_t Story_Log_Printf_NL(const char* format, ...); // 0x140467540
}
