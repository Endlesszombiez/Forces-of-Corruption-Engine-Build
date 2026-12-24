#pragma once
#include <cstdint>
namespace leaf {
std::uintptr_t Draw_Buffer_Primitives_SO(std::int32_t buffer,std::uint32_t first,std::int32_t indices,std::uint32_t start,std::uint32_t vertices,std::uint32_t primitives,std::int32_t type,std::uint32_t effect,std::int32_t alternate,std::int32_t cull); // 0x14013d740
void Reconcile_Own_Path_SO(void* self,void* old_object); // 0x140410340
void* Delete_Plan_Reference_List_SO(void* self,std::uint32_t flags); // 0x1406bac90
void Clear_Plan_Reference_List_SO(void* self); // 0x1406bb7b0
void Grow_Triple_Vector_SO(void* self,std::uint64_t count); // 0x140652e40
void* Insert_Triple_Vector_SO(void* self,void* position,void* value); // 0x140652a50
void Grow_Named_Value_Vector_SO(void* self,std::uint64_t count); // 0x140515120
}
namespace leaf {
void* Insert_Byte_Vector_SO(void* self,void* position,const std::uint8_t* value); // 0x14015cfc0
void Grow_Reference_Value_Vector_SO(void* self,std::uint64_t count); // 0x14012eba0
void Grow_Member_Value_Vector_SO(void* self,std::uint64_t count); // 0x1405152a0
void* Insert_Record32_Vector_SO(void* self,void* position,const void* value); // 0x140249390
void* Replace_Wide_Substring_SO(void* self,std::uint64_t offset,std::uint64_t removed,const wchar_t* source,std::uint64_t count); // 0x140201740
void Assign_Qword_Vector_SO(void* self,const void* first,const void* last); // 0x1405536d0
bool Close_Firewall_Port_SO(void* self,std::uint16_t port,const void* protocol); // 0x1402237f0
}
namespace leaf {
void Assign_Owner_Wide_Name_SO(void* unused,void* object,void* text); // 0x1404f3d60
std::uint32_t Parse_Goal_Type_SO(void* self,void* cursor); // 0x1406b81a0
void Exercise_Int_Tree_SO(); // 0x140065ef0
bool Is_Telekinesis_Target_SO(void* self,void* source,void* target); // 0x1406fe400
std::uintptr_t Record_Player_Event_Time_SO(void* self,std::uintptr_t pass_rdx,std::uintptr_t pass_r8,std::uintptr_t pass_r9); // 0x14066d490
}
namespace leaf {
void* Insert_Plain48_Vector_SO(void* self,void* position,const void* value); // 0x14014db70
void* Insert_String48_Vector_SO(void* self,void* position,void* value); // 0x140407250
void* Insert_Named56_Vector_SO(void* self,void* position,const void* value); // 0x140476860
void Assign_Reference_Vector_SO(void* self,void* first,void* last); // 0x140607b70
void Reset_Goal_Schedule_SO(void* self,std::uintptr_t pass_rdx,std::uintptr_t pass_r8,std::uintptr_t pass_r9); // 0x1406ca1f0
std::int32_t Collect_Retreatable_Objects_SO(void* self,std::int32_t player); // 0x140532c80
}

namespace leaf {
void* Insert_Shared80_Vector_SO(void* self,void* position,const void* value); // 0x140347e00
void* Insert_Player_Reference_Vector_SO(void* self,void* position,const void* value); // 0x1402915f0
}

namespace leaf {
void Remove_Indexed_Object_SO(void* self,void* object); // 0x1406c27d0
}

namespace leaf {
void Draw_Terrain_Tile_SO(void* self); // 0x1401b5dd0
}

namespace leaf {
void Fill_Spline_Draw_Buffers_SO(void* self,std::uintptr_t unused,const std::uint32_t* triple); // 0x140155220
std::uint8_t Draw_Spline_Lines_SO(void* self); // 0x1401578e0
}

namespace leaf {
void Place_Dragged_Selection_SO(void* self,void* selection,const void* point); // 0x140306d00
}

namespace leaf {
bool Activate_Base_Power_SO(void* self,void* object,std::uintptr_t pass_r8,std::uintptr_t pass_r9); // 0x1406efaf0
}

namespace leaf {
void Swap_Fleet_Widgets_SO(void* self,void* first,void* second); // 0x1403dca30
}

namespace leaf {
void* Pick_Object_At_Point_SO(void* unused,const float* point,void** output); // 0x140036600
}
