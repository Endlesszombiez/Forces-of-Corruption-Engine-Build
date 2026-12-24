#pragma once
#include <cstdint>
namespace leaf {
void Resize_Game_Entries_NO(void* self,std::uint32_t count,std::uint8_t setCount,std::uint8_t copyOld); // 0x14007c070
void Resize_Qword_Vector_NO(void* self,std::uint32_t count,std::uint8_t setCount,std::uint8_t copyOld); // 0x1401b9d30
void Resize_State_Vector_NO(void* self,std::uint32_t count,std::uint8_t setCount,std::uint8_t copyOld); // 0x140303e90
void Resize_Three_String_Vector_NO(void* self,std::uint32_t count,std::uint8_t setCount,std::uint8_t copyOld); // 0x14047efa0
void* Assign_Pointer_Vector_NO(void* self,const void* source); // 0x1400ccb90
void* Interpolate_Particle_Transform_NO(void* self,void* result,float blend); // 0x1401739e0
void Enumerate_Depth_Formats_NO(void* self,void* combo); // 0x1401a92a0
void Clear_Lens_Flare_Map_NO(void* self); // 0x140483600
std::uint32_t Load_Lua_User_Value_NO(void* reader,void* script,void** destination,void* context); // 0x1402491c0
std::uint8_t Join_Cached_Lobby_NO(void* self,std::int64_t id,const void* password,std::uint32_t* reason); // 0x14006d460
std::uint32_t AIPerceptionSystemClass_Save_NO(void* self,void* writer,std::uint8_t flag); // 0x1404dfd90
std::uintptr_t Update_Light_Pulses_NO(void* self); // 0x14052aa50
}
