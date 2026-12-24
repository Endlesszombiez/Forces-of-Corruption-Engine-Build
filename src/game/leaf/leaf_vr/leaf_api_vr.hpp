#pragma once
#include <cstdint>
namespace leaf {
void Service_Connection_Group_VR(void* self); // 0x140207e50
void Write_Profile_Node_XML_VR(void* node,std::int32_t indent); // 0x140216060
void Destroy_Strategic_UI_Members_VR(void* self); // 0x140354f30
bool Can_Target_Action_55_VR(void* self,void* source,void* target); // 0x140715250
void Find_Type16_Spatial_Ids_VR(void* self,const void* shape,void* output); // 0x140539680
void Notify_Owner_Visibility_VR(void* self,void* owner); // 0x1403a51e0
bool Is_Ability_Available_VR(void* self,std::int32_t ability); // 0x14039b310
void* Get_Current_Graphics_Detail_VR(void* output); // 0x14025e500
}
namespace leaf {
bool Gather_Allowed_Types_VR(void* self,void* output,void* object); // 0x14048d070
bool Dispatch_Global_Child_Events_VR(void* self,void* object,void* argument); // 0x1402e62a0
float Sum_Owner_Fleet_Values_VR(void* self,const std::int32_t* keys,std::uint8_t planetary,std::uint8_t alternate); // 0x1402ab880
}
namespace leaf {
void Kick_Lobby_Player_VR(void* self,void* player); // 0x140073870
void Script_Error_VR(void* self,const char* format,...); // 0x140248190
std::uintptr_t Print_Diagnostic_Back_Link_VR(void* self); // 0x1405f6650
void* Construct_SFX_Definition_VR(void* self,void* cursor,void* presets,std::int32_t id); // 0x140522010
}
namespace leaf {
void Emit_Particles_VR(void* self,float delta); // 0x1401655f0
void Integrate_Particle_Batch_VR(void* self,void* indices,float delta); // 0x140166350
void Retire_Particle_VR(void* self,std::int32_t index); // 0x14016a7d0
void Age_And_Integrate_Particles_VR(void* self,float delta); // 0x140166020
void Update_Particle_System_VR(void* self,float delta); // 0x1401640d0
void Integrate_Particle_VR(void* self,std::int32_t index,float delta); // 0x1401676a0
}
