#pragma once
#include <cstdint>
namespace leaf {
void* Allocate_Named_Lua_Script_ZM(const void* name); // 0x1402440f0
void Dispatch_Unit_Ability_Event_ZM(void* self); // 0x140430270
void Disable_Gravity_Well_ZM(void* object); // 0x1403a88a0
void Toggle_Named_Special_Ability_ZM(void* self, const char* name, std::uint8_t toggle); // 0x14037df00
bool Set_Type_Special_Ability_ZM(void* self, void* type, const void* name, std::uint8_t flag); // 0x140288890
std::uint32_t Set_Hardpoint_Special_Ability_ZM(void* self, std::uint8_t enabled); // 0x140384bb0
void* Construct_Hardpoint_ZM(void* self, void* owner, std::uint32_t index, void* type, float value); // 0x140381a90
std::uint32_t Prompt_Lua_Error_Reload_ZM(void* state); // 0x140246ad0
std::uint32_t Require_Lua_Script_ZM(void* self, const void* name); // 0x140245f80
bool Load_Named_Lua_Script_ZM(void* self, const void* name); // 0x140245e30
void** Acquire_Pooled_Lua_Script_ZM(void** output, const void* name, std::uint8_t discard); // 0x140244170
bool Attach_Object_Lua_Script_ZM(void* self, const char* name, std::uint8_t deferred); // 0x14038cf30
void Update_Hardpoint_Effects_ZM(void* self, std::uint8_t enabled, std::uint8_t destroyed); // 0x140384d00
void Initialize_Game_Object_ZM(void* self, std::uint8_t loading, std::uint8_t refresh, std::uint8_t reset_data); // 0x1403989a0
void* Construct_Placed_Game_Object_ZM(void* self, void* mode, void* type, std::int32_t owner, const float* position, const float* rotation, std::uint8_t height_adjust, std::uint8_t flags); // 0x140388b60
void Initialize_Special_Abilities_ZM(void* self, void* object, std::uint8_t loading, std::uint8_t refresh, void* mode); // 0x14037c050
}
