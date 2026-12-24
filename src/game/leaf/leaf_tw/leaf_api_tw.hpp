#pragma once
#include <cstdint>
namespace leaf {
void Select_Owned_Environment_TW(void* self,std::uint32_t kind); // 0x1404d9760
std::uintptr_t Draw_Owned_Meshes_TW(void* self,std::uintptr_t pass_rdx,std::uintptr_t pass_r8,std::uintptr_t pass_r9); // 0x140190ac0
void* Return_Bool_Table_TW(void* self); // 0x1406adbb0
void* Format_AI_Name_TW(void* self,void* output); // 0x1404b0420
void* Reset_Texture_Entries_TW(void* self); // 0x1401ed4e0
void* Find_Or_Create_Action_Settings_TW(void* self,std::int32_t key); // 0x1403b7d40
}

namespace leaf {
std::uintptr_t Draw_Render_State_TW(void* self,void* argument,std::uintptr_t pass_r8,std::uintptr_t pass_r9); // 0x14015e1a0
std::uint32_t Get_Steam_Friend_Text_TW(void*,std::uint64_t user,const void* key,void* output); // 0x14006db10
void* Load_Locked_Archive_Member_TW(void* self,std::int32_t id,std::int32_t member,std::uint32_t* bytes); // 0x140217d50
void Update_Object_Shadow_TW(void* self,const float* position,std::uintptr_t pass_r8,std::uintptr_t pass_r9); // 0x140035c30
void Remove_Object_Name_Entry_TW(void* self,const void* object); // 0x1404dfbe0
std::uint32_t Load_Action_Settings_TW(void* self,void* input); // 0x1405276a0
}

namespace leaf {
bool Load_Geometry_TW(void* self,void* input); // 0x1401a28b0
}

namespace leaf {
bool Contains_Integer_Text_TW(void* self,std::int32_t value); // 0x140203c40
std::uint32_t Load_Key_Tables_TW(void* self,void* input); // 0x140497620
}

namespace leaf {
void Initialize_Cache_Buffers_TW(void* self); // 0x14059d270
void* Create_Hint_Evaluator_TW(const void* name,const void* source); // 0x1406deca0
void Build_Render_Work_List_TW(); // 0x140116fb0
}

namespace leaf {
void Append_Object_Records_TW(void* self,void* object); // 0x14060da50
void Resize_Dynamic_WStrings_TW(void* self,std::int32_t size,bool set_count,bool copy); // 0x140022240
void* Format_Goal_Count_TW(void* self,void* output); // 0x1406c9ad0
void* Format_Goal_Description_TW(void* self,void* output); // 0x1406928e0
}

namespace leaf {
void Populate_Sample_List_TW(); // 0x1400f9080
void Sort_Lobby_Records_TW(); // 0x1400c2d10
}

namespace leaf {
std::uintptr_t Register_Goal_TW(void* self,void* value); // 0x140721480
void Allocate_Goal_Budget_TW(void* self,void* object); // 0x140610d30
}

namespace leaf {
void Update_Window_Swap_Chains_TW(); // 0x140176e80
void Emit_Path_Corner_TW(void* self,std::int32_t index,float* simple,float* corner); // 0x14015a8f0
}

namespace leaf {
void* Construct_Player_Profile_TW(void* self); // 0x140202510
}

namespace leaf {
std::uint8_t Apply_Object_Modifiers_TW(void* self,void* object,std::uintptr_t pass_r8,std::uintptr_t pass_r9); // 0x140703fe0
}

namespace leaf {
bool Render_Blend_Texture_TW(void* self); // 0x1401b7690
}

namespace leaf {
bool Load_Animation_TW(void* self,void* input,const void* name); // 0x14019df60
}
