#pragma once
#include <cstdint>
namespace leaf {
void Layout_Panel_Rows_YW(void* self, std::uint8_t alternate); // 0x140308890
void Select_Preview_Scenario_YW(void* self, std::int32_t index); // 0x140033d50
void Spawn_Panel_Model_YW(void* self, std::uint32_t id, const float* position, void* object); // 0x140355e00
void GameObjectClass_Refresh_Model_YW(void* self); // 0x1403a4820
void* Create_Selection_Controls_YW(void* self, void* object); // 0x1402ddac0
void Invalidate_Script_Files_YW(void* paths); // 0x140243880
void Stop_Scripted_Production_YW(void* self); // 0x1405f6a50
std::uint8_t Save_Build_Task_YW(void* self, void* writer); // 0x14064a470
void Resize_Texture_Settings_YW(void* self, std::int32_t capacity, std::uint8_t activate, std::uint8_t preserve); // 0x140139d10
void Show_Sell_Component_YW(void* self, void* object); // 0x1402dd250
void* Create_Object_Icon_YW(void* self, void* object, void* foreground, void* background, std::uint8_t inherit_color); // 0x1402e9800
void* Create_Panel_Component_YW(void* self, std::int32_t id, const char* text, std::int32_t position, std::uint8_t context, float scale, std::uint8_t alternate, std::uint8_t absolute); // 0x1402ebf50
std::uint32_t Save_Script_Owner_YW(void* self, void* script, void* writer); // 0x1405ffb70
void Set_Texture_Name_YW(void* self, const void* name); // 0x140159820
std::uintptr_t Set_Particle_Fraction_YW(void* self, float fraction); // 0x140161db0
void Configure_Global_Wipe_YW(const char* texture, const float* direction, float amount); // 0x140181b30
void Refresh_Water_Patch_YW(void* self); // 0x1401b6f30
void** Invoke_Named_Callback_YW(void* self, void** result, const char* name, void* arguments, std::uint8_t map); // 0x1402437c0
float Get_Model_Width_YW(void* self); // 0x140372d80
std::uint8_t FormationBlockStatus_Save_YW(void* self, void* script, void* writer); // 0x140512540
void Clear_Expired_Threat_Records_YW(void* self); // 0x140539b20
std::uint32_t Query_Swept_Ellipse_YW(void* self, void* query); // 0x1405d7c00
std::uintptr_t TheEvaluatorScriptManagerClass_Remove_YW(void* self, void* script); // 0x1405e79b0
std::uint8_t ProductionBlockStatus_Save_YW(void* self, void* script, void* writer); // 0x140696dd0
}

namespace leaf {
// Calls the existing anonymous BH routine through its required native binding.
// BH is protected local source; this facade never falls back to image resolution.
float* Normalize_Viewport_Point_YW(const void* viewport,float* output,float x,float y);
}
