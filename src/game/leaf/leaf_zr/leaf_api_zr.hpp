#pragma once
#include <cstdint>
class ChunkWriterClass;
namespace leaf {
void Recreate_Terrain_Callback_ZR(void* self); // 0x140138100
void Empty_Virtual_ZR(); // 0x1401b5710
void Validate_Tractor_Beam_ZR(void* self); // 0x140711150
void Validate_Remote_Bomb_ZR(void* self); // 0x14071a310
std::uint8_t Save_Global_Evaluators_ZR(ChunkWriterClass* writer); // 0x1404e00e0
void Drain_Resource_Vector_ZR(void* self,std::int32_t count,std::uintptr_t pass_r8,std::uintptr_t pass_r9); // 0x140144080
void Reset_Mode_Overlays_ZR(void* self); // 0x140302620
std::uintptr_t Change_Mode_Disable_Count_ZR(void* self,std::uint8_t decrement); // 0x14030efc0
}
namespace leaf {
std::uint32_t Save_Execution_Group_ZR(void* self,ChunkWriterClass* writer); // 0x1406900d0
bool Add_Eligible_Execution_Object_ZR(void* self,void* object); // 0x1406904b0
std::uintptr_t Initialize_Execution_Paths_ZR(void* self); // 0x140526120
std::uint8_t Build_Formation_For_Player_ZR(void* self,std::int32_t player,const float* position,void* type,std::uint8_t zones,std::uint8_t final_filter); // 0x1403b5f60
}
namespace leaf {
std::uint32_t Save_Manager_Objects_ZR(void* self,ChunkWriterClass* writer,std::uint8_t component_only,std::uint8_t omit_script); // 0x1402bac30
bool Resolve_Movement_Hop_ZR(void* self); // 0x1406aebf0
}
namespace leaf {
void Add_Objective_ZR(void* self,const void* key,const void* text,std::uint8_t flag,std::int32_t index); // 0x140326460
// Native first-match removal;optional panel rebuild,without completion sound.
std::int32_t Remove_Objective_GP(void* story,const void* key,std::uint8_t rebuild); // 0x14032aa70
}
namespace leaf {
std::uintptr_t Determine_Interaction_Cursor_ZR(void* self,void* input,const float* point,const float* command,void* build_type,std::uint8_t* output); // 0x140039980
}
namespace leaf {
void Populate_Fleet_Detail_ZR(void* self,void* object,std::uint8_t space,std::int32_t amount,void* control,std::uint8_t second_icon,std::uint8_t first_icon); // 0x1402eb070
}
namespace leaf {
std::uint32_t Build_Obstacle_Path_ZR(void* self,float padding,float* distance,float* next); // 0x140675ed0
}
