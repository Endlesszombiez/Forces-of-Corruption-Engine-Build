#pragma once
#include <cstdint>
namespace leaf {
void Reset_Shadow_References_UW(void* self); // 0x14014e7f0
void Set_Evaluator_Object_UW(void* self,void* object); // 0x1406d8320
void Remove_Child_Surface_Effects_UW(void* self,void* object,std::uint32_t pass_r8,std::uint32_t pass_r9); // 0x140645020
bool Add_Connection_If_Absent_UW(void* self,const void* key,void* required); // 0x1402080f0
void Add_Cull_Object_UW(void* self,void* object); // 0x14020e600
bool Initialize_Transit_Status_UW(void* self,void* fleet,void* destination,void* hop,float timeout); // 0x14071f9a0
void Set_Caption_UW(void* text); // 0x14009aae0
void Reset_Network_Port_UW(); // 0x1400d0ee0
void Append_Localized_Story_Text_UW(const char* key); // 0x1401061d0
}
namespace leaf {
void Set_Game_Type_Description_UW(std::int32_t index); // 0x1400a72e0
void Populate_Scenario_List_UW(); // 0x1400f4880
void Print_Tactical_AI_Mode_UW(void* self); // 0x1405f4e00
}
namespace leaf {
void Add_Contained_Type_Tooltips_UW(void* unused,void* tooltip,void* objects); // 0x14039e140
void Add_Fleet_Tooltips_UW(void* self,void* tooltip); // 0x14039e4e0
void Process_Lua_Dump_Request_UW(void* unused,void* connection,void* input); // 0x14024e610
std::uint32_t Initialize_Sound_Samples_UW(void* self,void* audio,std::int32_t language); // 0x140227b90
}

namespace leaf {
bool Connect_Player_Web_UW(); // 0x14002d790
}

namespace leaf {
void* Build_Thread_Callstacks_UW(void* self); // 0x140251840
}

namespace leaf {
void Print_Cached_Goal_Results_UW(void* self); // 0x140586d50
}

namespace leaf {
void Add_LAN_Player_UW(void* input); // 0x1400b2a50
}

namespace leaf {
std::int32_t Load_D3D_Effect_UW(void* self,const char* name,const char* path,void* context); // 0x1401ae720
}

namespace leaf {
void* Create_Defined_Story_Event_UW(void* source); // 0x1404562a0
}

namespace leaf {
bool Activate_Stealth_Recovery_UW(void* self,void* target); // 0x1405926e0
}

namespace leaf {
void Show_Hack_Superweapon_Dialog_UW(void* self,std::uint32_t first,std::uint32_t second); // 0x1403c8820
}

namespace leaf {
void Print_AI_Goal_UW(void* self); // 0x1406919a0
}

namespace leaf {
void* Merge_Internet_Player_Lists_UW(void* self); // 0x14006f7d0
}

namespace leaf {
void Destroy_Tactical_HUD_UW(void* self,std::uintptr_t pass_rdx,std::uintptr_t pass_r8,std::uintptr_t pass_r9); // 0x14002e8d0
}

namespace leaf {
bool Build_Terrain_Path_UW(void* self,void* input,void* output); // 0x140674870
}

namespace leaf {
void Update_Recruitment_Panel_UW(void* self); // 0x140316260
}
