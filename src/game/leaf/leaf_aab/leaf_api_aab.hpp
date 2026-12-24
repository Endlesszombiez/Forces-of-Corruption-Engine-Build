#pragma once
#include <cstdint>
namespace leaf {
void Clear_Formation_Vector_AAB(void* self); // 0x140425f90
void Queue_Formation_Command_Members_AAB(void* self, void* command); // 0x14041cf70
void Set_AI_Player_Name_AAB(void* self, const void* name); // 0x1402886d0
std::uint8_t Save_Mode_Fields_AAB(void* self, void* output, std::uint8_t componentOnly); // 0x1404b2d60
void Finish_Landing_Animation_AAB(void* self, void* state); // 0x140644040
void Eject_Garrison_Members_AAB(void* self, void* object, std::uint8_t immediate); // 0x140444ab0
void Update_Planet_Faction_AAB(void* self, void* object); // 0x1403fa160
std::uint32_t Update_Return_To_Destination_AAB(void* self, void* object, std::int32_t frame); // 0x140632af0
void Build_Mode_Perception_Records_AAB(void* self, void* object, void* definition, void* output, std::uint8_t special); // 0x1405f1d00
bool Apply_Tractor_Beam_AAB(void* self, void* source, void* target); // 0x140710130
void Remove_Ability_29_AAB(void* self, void* object, void* target); // 0x140705250
bool Neutralize_Target_AAB(void* self, void* source, void* target); // 0x140615fd0
bool Steal_Target_Vehicle_AAB(void* self, void* source, void* target); // 0x1407112f0
void Issue_Map_Move_AAB(void* self, const float* point, std::uint8_t queued, std::uint8_t sound); // 0x14003b090
void Shutdown_Game_Resources_AAB(); // 0x14004da50
void Update_Hero_Clash_AAB(void* self); // 0x1406ad230
void Apply_Radial_Ion_Stun_AAB(void* self, void* type); // 0x1404cbbb0
std::uint8_t Initialize_Mode_Script_AAB(void* self); // 0x1404d3a80
void Reset_Command_Selection_AAB(); // 0x140037840
void Initialize_Text_Validation_AAB(); // 0x14011fc60
std::uint32_t Initialize_Command_Bar_AAB(void* self, const void* filename, std::uintptr_t p3, std::uintptr_t p4, std::uintptr_t p5, std::uintptr_t p6, std::uintptr_t p7, std::uintptr_t p8, std::uintptr_t p9, std::uintptr_t p10, std::uintptr_t p11, std::uintptr_t p12, std::uintptr_t p13, std::uintptr_t p14, std::uintptr_t p15, std::uintptr_t p16, std::uintptr_t p17, std::uintptr_t p18, std::uintptr_t p19, std::uintptr_t p20, std::uintptr_t p21, std::uintptr_t p22, std::uintptr_t p23, std::uintptr_t p24, std::uintptr_t p25, std::uintptr_t p26, std::uintptr_t p27, std::uintptr_t p28, std::uintptr_t p29, std::uintptr_t p30, std::uintptr_t p31, std::uintptr_t p32, std::uintptr_t p33, std::uintptr_t p34, std::uint8_t refresh); // 0x14030ae50
}
namespace leaf {
void Update_Object_Target_Effects_AAB(void* self); // 0x1402b4440
}

namespace game_stl {struct String;}
namespace leaf {bool Load_Command_Settings_AAB(void*,const game_stl::String*,std::uint8_t);}
