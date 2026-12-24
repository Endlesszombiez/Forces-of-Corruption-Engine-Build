#pragma once
#include <cstdint>
namespace leaf {
void* Construct_Steam_Peer_Lobby_PY(void* self); // 0x14006ca10
std::uint32_t Shutdown_Render_Device_PY(); // 0x140179d40
std::uint32_t Set_Render_Target_Scale_PY(void* self,float x,float y,std::uint32_t format); // 0x1401980c0
std::uint32_t Bind_Render_Target_PY(void* self,std::int32_t index,std::uint32_t face); // 0x140198260
std::uint32_t Copy_Render_Target_To_Back_Buffer_PY(void* self,std::uint32_t face); // 0x140198380
std::uint32_t Set_Depth_Buffer_Scale_PY(void* self,float x,float y,std::uint32_t format); // 0x1401989b0
std::uintptr_t Clear_Type_Selection_Vector_PY(void* self); // 0x1402e7560
void* Find_Nested_Mode_Object_Type_PY(void* key,void* type); // 0x14035d800
std::uintptr_t Ensure_Squad_Leader_Locomotor_PY(void* self); // 0x140406230
float* Clamp_Offset_Position_To_Mode_PY(void* self,float* point,void* object); // 0x140583200
bool Set_Aiming_Target_Object_PY(void* self,void* target); // 0x140632050
}
