#pragma once
namespace leaf_ff {
bool Reset_Mode_And_Set_Global_State_Entry(void*);
void Clear_Pending_Pointers_If_Equal_Entry(void*,void*);
void Set_Child_Values_And_Refresh_Entry(void*,float,float);
}

namespace leaf_ff {void* Assign_Recordings_Directory_Entry(const char*);}
namespace leaf_ff {bool Is_Cinematic_Mode_Three_Active(void*);}
