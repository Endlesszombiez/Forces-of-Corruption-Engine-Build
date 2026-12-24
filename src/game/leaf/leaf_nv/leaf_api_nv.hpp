#pragma once
#include <cstdint>
namespace leaf {
void Resize_Records16_NV(void* self,std::int32_t count,std::uint8_t setCount,std::uint8_t copyOld); // 0x1403fdcb0
void Resize_Records24_NV(void* self,std::int32_t count,std::uint8_t setCount,std::uint8_t copyOld); // 0x1404bb730
std::int32_t Open_Prioritized_Stream_NV(void* self,const void* filename,float volume,std::int32_t priority,float fade,float pan); // 0x14022ca30
void* Register_Packet_Magic_NV(void* self); // 0x140207600
std::int32_t Display_D3D_Error_NV(std::int32_t error,std::int32_t action); // 0x14017a460
std::uintptr_t Set_Additive_UV_Offset_NV(void* self,float amount); // 0x1405023a0
std::uintptr_t Set_Shield_Shader_Color_NV(void* unused,void* object,const void* color); // 0x14056b2d0
std::uint32_t alHModel_Intersect_Ray_NV(void* self,void* query); // 0x14012c9c0
std::uintptr_t Scene2dClass_Clear_Primitives_NV(void* self); // 0x14025c680
std::uintptr_t NeutralizeHeroAbilityClass_Validate_NV(void* self); // 0x140617f70
std::uint32_t MovingVsMovingCollisionClass_Try_Clear_NV(void* self); // 0x1406807e0
}
