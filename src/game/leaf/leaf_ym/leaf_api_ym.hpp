#pragma once
#include <cstdint>
namespace leaf {
void Clear_Global_Selection_YM(std::uint8_t play_sound); // 0x140037920
void* Find_Filtered_Perception_YM(void* self,std::uint32_t category,std::uintptr_t unused,void* excluded,void* included); // 0x140664450
void Begin_Special_Animation_YM(void* unused,void* object); // 0x140643a30
bool Hide_Muzzle_Flash_YM(void* self); // 0x14071ec30
void Update_Bombardment_Position_YM(void* self); // 0x14052aff0
bool Schedule_Animation_YM(void* unused,void* object,std::uint32_t animation,float duration,std::uint32_t transition,float speed); // 0x14058f030
void Begin_Idle_Animation_YM(void* object,std::uint8_t conditional); // 0x140569400
}
namespace leaf {
void Remove_Component_YM(void* self,void* component); // 0x1403057b0
void Begin_Component_Drag_YM(void* self); // 0x140346de0
void Show_Slice_Dialog_YM(void* pairs,std::uint32_t selected,float value,void* callback); // 0x1400f5200
void Read_Vertex_Buffer_YM(void* self,void* reader); // 0x1401893d0
void Read_Legacy_Vertex_Buffer_YM(void* self,void* reader); // 0x140189630
}
namespace leaf {
bool Resume_Path_YM(void* self); // 0x140642530
bool Finish_Path_YM(void* self,std::uint32_t* error); // 0x14063a8e0
bool Begin_Generic_Attack_YM(void* self,void* object,void* target); // 0x140700100
void Update_Stealth_Color_YM(void* self,void* object,std::int32_t revealer); // 0x140714b40
}
namespace leaf {
void Start_Story_Goal_YM(const char* name,std::int32_t category); // 0x140109f20
void Refresh_Planet_Slots_YM(); // 0x14011d2f0
}
namespace leaf {
bool Initialize_Visible_Locations_YM(void* self); // 0x1406d5b70
void* Collect_Swept_Candidates_YM(void* self,void* ids,std::uint8_t expand); // 0x140677340
}
namespace leaf {
void Handle_Audio_Audition_Event_YM(void* event); // 0x140059620
void Show_Story_Dialog_YM(void* story,const void* text,std::uint8_t choice,void* callback); // 0x140104b00
}
namespace leaf {
bool Begin_Beam_Attack_YM(void* self,void* object,void* target); // 0x1407013d0
void Update_Beam_Attack_YM(void* self,void* object); // 0x1406fd880
}
namespace leaf {
void Handle_Autoresolve_Event_YM(void* event); // 0x1400dc5d0
}
namespace leaf {
void Initialize_SFX_Validation_YM(); // 0x1400e5240
void Handle_Speech_Tool_Event_YM(void* event); // 0x1400f6f60
}
