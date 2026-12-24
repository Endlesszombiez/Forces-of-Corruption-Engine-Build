#pragma once
#include <cstdint>
namespace leaf {
enum class Planetary_Vector_Kind_OA {Built,Upgrades,Lines,Trade,Visibility,ObjectPointers,TypePointers};
void Install_Planetary_Vector_Table_OA(void* self,Planetary_Vector_Kind_OA kind) noexcept;
void Install_Planetary_Data_Table_OA(void* self) noexcept;
std::uint32_t Load_Planetary_Data_OA(void* self,void* input); // 0x1404b8c70
bool Validate_Lobby_Teams_OA(void* first,void* second,std::int32_t* reason); // 0x1400fe510
void Reallocate_Dword_Vector_Empty_OA(void* object); // 0x140138f90
bool Load_Key_Value_Vector_OA(void* object,void* input); // 0x140212a10
void Append_Global_Dword_Vector_OA(const std::int32_t* values,std::int32_t count); // 0x14032ba40
bool Load_Trade_Route_Links_OA(void* object,void* input); // 0x1404ba3d0
std::uint32_t TacticalAIManager_Load_OA(void* object,void* input,std::uint8_t flag); // 0x1405f5680
void Destroy_Score_Owner_OA(void* object); // 0x1406946c0
std::uintptr_t Render_GUI_Lines_OA(void* object); // 0x140300a00
void Update_GUI_Progress_OA(void* object); // 0x140314360
void* PlanetaryDataPack_Construct_OA(void* object,std::uint32_t a,std::uint32_t b,std::uint32_t c,std::uint32_t d,std::uint32_t e); // 0x1404b5700
}
