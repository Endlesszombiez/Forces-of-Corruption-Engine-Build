#pragma once
#include <cstdint>
namespace leaf {
std::uintptr_t alTerrain_Resize_Grid_OG(void* self,std::int32_t x,std::int32_t y); // 0x140131980
void* Insertion_Sort_Particles_OG(void* begin,void* end); // 0x140174f60
void Make_Particles_Heap_OG(void* begin,void* end); // 0x140175110
std::uintptr_t Capture_Back_Buffer_OG(void** output,std::uint32_t* size); // 0x140178df0
std::uint64_t Find_Media_File_OG(char* output,std::int32_t capacity,const char* filename); // 0x1401a6be0
void alD3dEffect_Read_Annotations_OG(void* self); // 0x1401b0690
void Resize_Color_Array_OG(void* self,std::uint32_t requested,std::uint8_t set_count,std::uint8_t preserve); // 0x140297b20
bool Has_Opposing_Active_Forces_OG(void* registry,void* change); // 0x1402befe0
void Clear_Weather_State_OG(void* self); // 0x140324200
std::uint32_t Read_Network_Record_OG(void* self,void* stream); // 0x140523010
std::uint32_t Save_Planetary_Bombardment_OG(void* self,void* writer); // 0x140529c90
std::uintptr_t SlicerAbilityClass_Validate_OG(void* self); // 0x140619980
}
