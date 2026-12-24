#pragma once
#include <cstdint>
namespace leaf {
void Request_Indexed_Space_Retreat_YO(); // 0x1400dca40
bool Recreate_Dynamic_Index_Buffer_YO(void* self,std::int32_t count); // 0x1401acf60
void Refund_Active_Task_YO(void* self); // 0x14053ba60
bool Is_Perception_Member_YO(void* self,void* object,std::uint32_t category,std::uint8_t cached); // 0x140664560
void Finish_Special_Animation_YO(void* unused,void* object); // 0x1406f77b0
void Apply_Owner_Render_Color_YO(void* self); // 0x140501860
void Activate_Object_Toggle_YO(void* self,void* object); // 0x14031f760
}
namespace leaf {
void Destroy_Terrain_Track_YO(void* self); // 0x140153cd0
void Destroy_Potential_Plan_YO(void* self); // 0x1406bec20
bool Register_Land_Visibility_Evaluators_YO(void* self); // 0x1406d4460
}
namespace leaf {
void Handle_Story_Dialog_Event_YO(void* event); // 0x140105270
bool Start_Target_Interaction_YO(void* self,void* object,void* target); // 0x140713ff0
bool Start_Special_Target_Animation_YO(void* self,void* object,void* target); // 0x1406f7660
void Receive_Timed_Ability_Signal_YO(void* self,void* generator,std::int32_t signal,std::uintptr_t data); // 0x1405944f0
}
namespace leaf {
void Start_Weather_Audio_YO(void* self,std::uint32_t weather,float intensity,std::uint32_t choice); // 0x140323110
void Update_Animation_Transition_YO(void* self,std::uint8_t enabled); // 0x14061d300
float Average_Production_Time_YO(void* self,void* type,std::uint32_t category,std::uint8_t queue); // 0x140664210
}
namespace leaf {
bool Update_Landing_Animation_YO(void* self); // 0x140641df0
bool Update_Movement_Animation_YO(void* self,std::uint32_t* error); // 0x14061f510
void Update_Object_Fade_YO(void* self,void* object,std::int32_t revealer); // 0x140592e80
}
namespace leaf {
void Show_Neutralize_Hero_Dialog_YO(void* records,std::uint32_t mode,void* context); // 0x1400d1f00
bool Sabotage_Production_YO(void* unused,void* source,void* target,std::int32_t index); // 0x1405b2f50
}
namespace leaf {
std::uint32_t Refine_Path_Clearance_YO(void* self,const void* input,void* output); // 0x1405a2830
}
namespace leaf {
bool Update_Turn_Animation_YO(void* self); // 0x140642740
}
namespace leaf {
bool Build_Terrain_Overlay_Mesh_YO(void* self,void* terrain); // 0x1401bb220
}
namespace leaf {
void Handle_Slider_Event_YO(void* self,void* event); // 0x1401d6290
void Initialize_Speech_Validation_YO(); // 0x1400f6240
}
