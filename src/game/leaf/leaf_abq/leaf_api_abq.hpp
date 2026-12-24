#pragma once
#include <cstdint>
namespace leaf {
void Update_Player_State_ABQ(void* self); // 0x140287e70
void Place_Next_Reinforcement_ABQ(void* self); // 0x140722e80
void Apply_Pending_Pause_UI_ABQ(void* self); // 0x14031f870
void Add_Tooltip_Grid_Image_ABQ(void* self,const void* name,std::int32_t row,std::int32_t column,void* color,void* texture); // 0x1403b0b30
bool Select_Previous_Planet_By_Owner_ABQ(void* self); // 0x1403cd410
void AIDiagsNode_Set_Text_ABQ(void* self,void* text,std::uint8_t* handled); // 0x1405f61e0
}
