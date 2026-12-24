#pragma once
#include <cstdint>
namespace leaf {
void Shutdown_Owned_Script_YV(void* self); // 0x1404d6400
std::uintptr_t Sample_And_Refresh_Particles_YV(void* self); // 0x1401628a0
void Update_Income_Summary_YV(void* self,std::int32_t frame); // 0x140110430
float Get_Scaled_Model_Radius_YV(void* self); // 0x140372ce0
void Flush_Ready_Victory_Checks_YV(void* self);
void End_Deferred_Pairs_YV(void* self,std::uint8_t flush); // 0x1403440a0
void End_All_Deferred_Pairs_YV(void* self,std::uint8_t flush); // 0x140343f80
std::uint32_t Save_Timed_Values_YV(void* self,void* script,void* writer); // 0x1406a40f0
std::uint32_t Save_Value_List_Pair_YV(void* self,void* script,void* writer); // 0x14025a950
std::uint8_t Save_Command_References_YV(void* self,void* script,void* writer); // 0x14071ff50
void Set_Particle_Transition_YV(void* self,std::uint32_t kind,const float* value,float duration); // 0x140173220
void Ensure_Command_Widget_YV(void* self); // 0x1402e9700
std::uint8_t Update_Shield_State_YV(void* self,void* object,std::uint8_t force); // 0x14056bb00
std::int32_t Create_Script_Thread_YV(void* self,const char* name,void* argument,std::uint8_t allow_missing); // 0x140244740
std::uint8_t Save_Script_Threads_YV(void* self,void* writer); // 0x140247e50
void Invoke_GUI_Command_YV(void* self,std::int32_t command,void* arguments,std::uint8_t queued); // 0x1406006b0
std::uint32_t Initialize_Primitive_Rendering_YV(); // 0x14017e1a0
std::uint32_t Update_Parent_Offset_Movement_YV(void* self,void* object,std::int32_t frame); // 0x14062ca10
std::uint32_t Update_Path_Movement_YV(void* self,void* object,std::int32_t frame); // 0x140639e90
}
namespace leaf {
void Create_Fogged_Model_YV(void* self,void* object); // 0x1404eb020
void Refit_Weighted_Categories_YV(void* self,float budget,void* player,void* counts,float divisor,std::int32_t maximum,void* output); // 0x1406cd950
}
namespace leaf {
void Populate_Tactical_Preview_YV(); // 0x14008f6c0
}
