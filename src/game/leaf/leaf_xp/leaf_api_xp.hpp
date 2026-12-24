#pragma once
#include <cstdint>
namespace leaf {
std::uint64_t Lookup_Category_XP(void* object,const void* name); // 0x14046e870
bool Try_Lookup_Category_XP(void* object,const void* name,std::uint64_t* output); // 0x14046e9d0
void Clear_Object_References_XP(void* object,void* target); // 0x1404d34b0
void Collect_Particle_Distances_XP(void* object,const void* matrix,void* output); // 0x140168810
void Update_Text_Draw_XP(void* object); // 0x14007d7b0
void* Collect_Weighted_Masks_XP(void* object,std::uintptr_t argument,std::uintptr_t extra); // 0x140374010
void Append_Spaced_Ribbon_Point_XP(void* object,const float* position); // 0x140159970
void* Construct_Player_Wrapper_XP(void* object); // 0x140600d00
void Create_Connection_Line_XP(void* unused,void* source,void* destination); // 0x1403f4b50
std::uint32_t Load_Personality_File_XP(void* object,const void* filename,std::uint8_t replace); // 0x1404e9ad0
void Open_Sample_Readme_XP(void* window,const char* sample); // 0x1401a7c20
void* Load_Bitfield_Converter_XP(const void* prefix,const void* name); // 0x14046b350
std::uintptr_t Apply_Water_Effect_XP(void* object,void* parameters); // 0x140193280
void Rebuild_Session_Entries_XP(); // 0x1400b45b0
bool Select_Mouse_Widget_XP(void* object,const float* input,void** output); // 0x1402fbc70
}
