#pragma once
#include <cstdint>
namespace leaf {
void* Insert_Pair_SK(void* self,void* position,const void* value); // 0x1405c42a0
void* Insert_Record36_SK(void* self,void* position,const void* value); // 0x14019a090
void* Insert_Record144_SK(void* self,void* position,const void* value); // 0x1401d2b80
void* Insert_Record260_SK(void* self,void* position,const void* value); // 0x1401bbae0
void Reset_Record104_Capacity_SK(void* self,std::uint64_t count); // 0x1400d2f00
void Grow_Id_Pointers_SK(void* self,std::uint64_t count); // 0x140596140
void Grow_Triple_Pointers_SK(void* self,std::uint64_t count); // 0x14059f6f0
void Grow_Reference_Pairs_SK(void* self,std::uint64_t count); // 0x1404e5520
void Grow_Lua_Tuples_SK(void* self,std::uint64_t count); // 0x14056cfb0
void Grow_Records80_SK(void* self,std::uint64_t count); // 0x140126d00
void Grow_Named_References_SK(void* self,std::uint64_t count); // 0x140515490
}
namespace leaf {
bool Socket_Bytes_Available_SK(void* self,std::uint64_t* output); // 0x140227230
bool Contains_Locked_Id_SK(void* self,std::int32_t id); // 0x14021adb0
void* Find_Player_In_Game_SK(void* self,const void* name,std::int32_t occurrence); // 0x140335830
void* Insert_Wide_Name_SK(void* self,void* output,const void* value); // 0x14008c550
void Cancel_Object_Effect_SK(void* self,void* target,void* source); // 0x14048cdd0
void Position_Target_Tooltip_SK(void* self); // 0x1403dd890
}
namespace leaf {
void Sample_Terrain_SK(void* self,float x,float y,float* position,float* normal); // 0x140135350
bool Resolve_Object_Location_SK(void* self,const void* input,void* output,bool use_a); // 0x14049d640
}
namespace leaf {
void Print_Particle_Systems_SK(void* self); // 0x140199cb0
void Service_Plan_Priorities_SK(void* self); // 0x1406bc5c0
}
namespace leaf {
std::uint32_t Parse_Xml_Attributes_SK(void* self,void* output); // 0x14023a180
}
namespace leaf {
void Update_Path_Object_Signal_SK(void* self,void* source,std::int32_t signal,void* replacement); // 0x140421500
}
namespace leaf {
void Process_Frame_Events_SK(void* self,std::int32_t frame); // 0x1402c0c70
}
namespace leaf {
std::uint32_t Parse_Map_UI_Objects_SK(void* unused,const void* filename,void* output); // 0x14047c670
void Discover_Local_Addresses_SK(); // 0x140208bd0
}
namespace leaf {
std::uint8_t Initialize_Symbols_SK(); // 0x14023b830
}
