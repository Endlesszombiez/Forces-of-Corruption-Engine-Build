#pragma once
#include <cstdint>
namespace leaf {
bool Lua_Category_Weight_RU(void* unused,void* table,double* output); // 0x140737ee0
void Restart_Slot_Animation_RU(std::int32_t index,std::int32_t group,std::uint32_t animation,std::uint8_t mode); // 0x140347cd0
void Update_Tracked_Models_RU(float time); // 0x1402718e0
float Sum_Cell_List_Threats_RU(void* self,void* list,std::uint64_t mask,void* player,std::uint8_t relation,float adjustment,void* excluded,void* faction); // 0x1406544a0
float Sum_Rectangle_Threats_RU(void* self,const float* rect,std::uint64_t mask,void* player,std::uint8_t relation,float adjustment,void* excluded,void* faction); // 0x140654290
void Update_Pulse_Components_RU(void* self,float delta); // 0x140315c40
void Update_Timed_Models_RU(void* self,float delta); // 0x140358700
bool Initialize_D3D_Application_RU(void* window,void* focus,void* configuration,std::uint8_t reference,std::uint8_t fullscreen,std::uint32_t width,std::uint32_t height,std::uint32_t format,void* monitor); // 0x140176160
}
