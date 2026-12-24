#pragma once
#include <cstdint>
namespace leaf {
void Flash_Containing_Fleet_AAN(void* self,void* object,const char* text,std::uint8_t arrow); // 0x1402f5490
void Reward_Flash_Fleet_With_Unit_AAN(void* self); // 0x14045eed0
void Reward_Unique_Unit_AAN(void* self,void* planet); // 0x1404626a0
void Reset_Story_Group_AAN(void* self,const char* name); // 0x14052fc70
void Trigger_Story_Event_AAN(void* self,void* context,std::uint8_t force); // 0x140455db0
void Recheck_Story_Dependencies_AAN(void* self); // 0x14045c470
}
