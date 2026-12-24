#pragma once
#include <cstdint>
namespace leaf {
void Add_Text_Forward_TU(const char* text); // 0x14013e160
std::int32_t Allocate_Vertex_Stream_TU(std::int32_t count,std::int32_t* index); // 0x140180460
void Collect_Overlapping_Spheres_TU(void* self,const float* center,float radius,void* output); // 0x140199a50
void Rebuild_Object_Record_Map_TU(void* self); // 0x140503880
void Enable_Group_Select_Controls_TU(); // 0x1400aa640
void Set_Layout_Mode_TU(void* self,std::int32_t mode); // 0x140181a50
void* Copy_Connection_Description_TU(void* self,const void* source); // 0x140226420
void* Choose_Voice_TU(void* self,std::int32_t priority,const float* position,std::uintptr_t unused,std::int32_t* index); // 0x14022afb0
}

namespace leaf {
void* Clone_Text_Gadget_TU(void* self); // 0x1401edf00
void Add_Translated_Render_Clone_TU(void* self,const float* position); // 0x14003ec60
bool Remove_Matching_Effect_Records_TU(void* self,void* source,void* target); // 0x1406fb1f0
}

namespace leaf {
std::uint8_t Save_Game_Metadata_TU(void* unused,void* stream,const void* title); // 0x140053950
std::uint32_t Load_Named_Records_TU(void* self,void* unused,void* stream); // 0x14068dcf0
}

namespace leaf {
std::uint32_t Draw_Current_Buffer_TU(std::int32_t kind,std::uint32_t effect,std::int32_t alternate,std::int32_t cull); // 0x14017fc70
void Resize_Dialog_Layout_TU(void* self,std::uint8_t notify); // 0x1401e31f0
}

namespace leaf {
void Clip_Polygon_To_Plane_TU(void* self,const float* plane); // 0x14019c9d0
std::uint32_t Match_Filename_Wildcard_TU(const void* self,const void* filename); // 0x14021b8c0
}

namespace leaf {
void Update_Political_Leaning_TU(void* self,void* source,void* target,std::int32_t* player); // 0x1403f5710
void Update_Drag_Selection_TU(void* self,void* component); // 0x1403df630
}

namespace leaf {
void Notify_Collisions_For_Object_TU(void* self,void* object); // 0x14050a020
void Queue_Lua_Command_TU(void* self,std::int32_t thread,const void* first,std::uint32_t kind,const void* second); // 0x140251360
}

namespace leaf {
void Parse_Gadget_Value_And_Text_TU(void* unused,void* output,void* iterator); // 0x1401dc920
bool Pop_Steam_Message_TU(void* self,void* message,void* name,std::int32_t* player,std::uint64_t* user); // 0x1400712b0
bool Verify_Executable_Access_TU(); // 0x14007f880
}

namespace leaf {
bool Is_Multiplayer_Save_TU(void* self,const void* filename); // 0x140055250
std::uint32_t Load_Listener_Maps_TU(void* self,void* stream); // 0x140221130
bool Add_Timed_Effect_Record_TU(void* self,void* source,void* target); // 0x140709640
}

namespace leaf {
void Create_Target_Beams_TU(void* self,void* source,void* output); // 0x1406fdc40
}

namespace leaf {
float Calculate_Modifier_Complement_TU(void* self,void* object,std::uint64_t key); // 0x140559c10
}

namespace leaf {
void Read_UPnP_Service_Properties_TU(void* self,void* input); // 0x140224b90
}

namespace leaf {
void Update_Tractor_Beam_TU(void* unused,void* source,void* target); // 0x140710c70
}

namespace leaf {
bool Is_Movement_Within_Range_TU(void* self); // 0x1404165f0
}

namespace leaf {
void Select_Other_Objects_TU(void* unused,void* source); // 0x14030d010
}

namespace leaf {
void Update_Requirement_Gadgets_TU(void* self); // 0x1403e6630
}

namespace leaf {
void Limit_Path_Turn_Speeds_TU(void* input,void* object,void* output); // 0x1405070b0
}
