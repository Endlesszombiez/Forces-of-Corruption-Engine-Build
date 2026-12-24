#pragma once
#include <cstdint>
namespace leaf {
bool Start_Group_Cinematic_AAP(void* self); // 0x1402cc780
void Begin_Cursor_Cinematic_AAP(void* self, std::uint8_t flag); // 0x1402cd010
bool Start_Object_Cinematic_AAP(void* self, void* mode, void* object, std::int32_t child); // 0x1404a53f0
bool Start_Interesting_Object_Cinematic_AAP(void* self, std::uint8_t random); // 0x1402cd930
bool Start_Cinematic_AAP(void* self, std::uint8_t flag); // 0x1402cca80
void Initialize_Galactic_Players_AAP(void* self, std::uint32_t kind, void* battle, void* settings); // 0x140292050
void Reset_Players_And_Colors_AAP(void* self, std::uint8_t preserveScoring); // 0x140297630
void Create_Default_Players_AAP(void* self, std::uint8_t defaultsOnly); // 0x140293390
void Start_Game_Mode_AAP(void* self, std::int32_t modeKind, void* battle); // 0x14028e890
bool Load_Map_AAP(const void* filename, std::int32_t requested, std::uint32_t player, std::uint32_t gameKind, std::uint8_t standalone); // 0x140056480
void Advance_Demo_Map_AAP(void* self); // 0x140022f10
void Setup_Main_Menu_AAP(); // 0x1400c6c30
}
