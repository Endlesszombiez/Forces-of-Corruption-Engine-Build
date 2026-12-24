#pragma once
#include <cstdint>
namespace leaf {
void Reload_Textures_If_Enabled_SZ(std::uint8_t force); // 0x14013e840
void* Copy_Composite_Vectors_SZ(void* self,const void* source); // 0x1405a68b0
void Log_Named_Values_SZ(void* self); // 0x14022b160
void Handle_Peer_Stop_SZ(void* peer,void* context,const void* key); // 0x14023c8a0
bool Check_Target_Budget_SZ(void* unused,void* object,void* target,std::uint8_t flag); // 0x14054ad30
bool Reset_First_Task_SZ(void* unused,void* object,std::int32_t index); // 0x1404033c0
std::uint32_t Contains_Locked_Name_SZ(void* self,const void* name); // 0x1402171c0
void* Find_Locked_Id_SZ(void* self,std::int32_t id); // 0x14021b210
bool Reset_Connection_SZ(void* self,std::int32_t index); // 0x14022a9d0
void* Find_Or_Insert_String_SZ(void* self,const std::uint32_t* key); // 0x14036ff30
void Resize_Zero_Records44_SZ(void* self,std::uint64_t count); // 0x14015d780
void* Grow_Matrices_SZ(void* self,std::uint64_t count); // 0x140147ed0
void Grow_Zero_Records24_SZ(void* self,std::uint64_t count); // 0x14053b450
void* Insert_Record52_SZ(void* self,void* position,const void* value); // 0x14040b910
void* Insert_Owned_Record40_SZ(void* self,void* position,const void* value); // 0x14068d280
void Draw_Polyline_SZ(void* self); // 0x140428ff0
void Draw_Colored_Quads_SZ(void* self); // 0x14037fa50
void Draw_Effect_Batches_SZ(std::int32_t buffer,std::uintptr_t unused,std::uint32_t first); // 0x14026f440
void Update_Player_Relations_SZ(void* self); // 0x140297470
std::uintptr_t Draw_Material_Passes_SZ(void* self,std::uintptr_t parameter,std::uintptr_t values); // 0x1401908d0
bool Queue_Special_Ability_SZ(void* unused,void* object,void* ability); // 0x1403cf3c0
void Clear_Contained_GUI_Indices_SZ(void* unused,void* object); // 0x1403ccbe0
void Queue_Uppercase_Name_SZ(void* self,std::int32_t index); // 0x14027ffa0
void Refresh_Owner_Color_SZ(void* self); // 0x1403a9630
void Draw_Target_Marker_SZ(void* self); // 0x1402fce50
void* Construct_Packet_Sequencer_SZ(void* self,const void* key,void* peer); // 0x14023c430
void Clear_Fogged_Models_SZ(void* self); // 0x1404eae10
float Aggregate_Trade_Route_Modifiers_SZ(void* unused,void* object,void* output,std::uint8_t bypass); // 0x1403f6210
} // namespace leaf
