#pragma once
#include "draw_text.hpp"
namespace engine::graphics {
struct Teletype_Text {
 Draw_Text Label;float Interval,Remaining;std::uint8_t White,Paddingd1[3];
 float Fade_Duration,Fade_Remaining;float Target_Top[4],Target_Bottom[4];std::uint8_t Paddingfc[4];
 game_stl::WString Visible;Draw_Primitive Marker;std::uint8_t Marker_Active,Padding161[7];
};
static_assert(sizeof(Teletype_Text)==0x168 && offsetof(Teletype_Text,Visible)==0x100);
static_assert(offsetof(Teletype_Text,Marker)==0x120 && offsetof(Teletype_Text,Marker_Active)==0x160);
bool Is_Teletype_Text(const Draw_Primitive*);
void* Construct_Teletype_Text(void*,const void*,float,float,const float*,void*,std::uint8_t,std::uint8_t,float,std::uint8_t,float);
void* Copy_Teletype_Text(void*,const void*);
void* Clone_Teletype_Text(void*);
void* Assign_Teletype_Text(void*,const void*);
void* Delete_Teletype_Text(void*,std::uint32_t);
void* Delete_Teletype_Text_Reference(void*,std::uint32_t);
void Reset_Teletype_Text(void*,const void*,void*,std::uint8_t,std::uint8_t);
// Finite nonnegative delta required. Invalid interval reveals immediately;
// finite positive timing retains strict-negative boundaries, bounded by text size.
void Tick_Teletype_Text(void*,float);
void Queue_Teletype_Text(void*);
bool Teletype_Text_Complete(const void*);
float* Teletype_Text_UV(void*,std::uint32_t*,float*,std::uint32_t*,float*);
std::uintptr_t Teletype_Text_Edges(void*,float*,float*,float*,float*);
std::uintptr_t Set_Teletype_Text_Color(void*,const void*);
std::uintptr_t Set_Teletype_Text_Bottom(void*,const float*);
void Set_Teletype_Text_Top(void*,const void*);
}
