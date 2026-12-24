#pragma once
#include <cstdint>
namespace leaf {
void Register_Ability_Ready_UF(); // 0x14001b2a0
void Register_Unit_Damaged_UF(); // 0x14001cd50
void* Find_Localized_Text_UF(void* self,std::uint32_t key); // 0x1401faa20
std::uintptr_t Update_Timed_Light_UF(void* self,float elapsed); // 0x14014ac20
std::uint32_t Pop_Message_UF(void* self,std::uint32_t* first,std::uint32_t* second,void* text); // 0x140225d80
std::uint32_t Load_Story_Names_UF(void* self,void* input); // 0x14045ba80
std::uint32_t Load_Collision_System_UF(void* self,void* input); // 0x140509660
}
namespace leaf {
void Describe_Lua_Value_UF(void* state,std::int32_t* type,void* text,std::uint8_t pop); // 0x1402527f0
std::uint32_t Append_Game_Options_UF(void* unused,void* output,const void* options); // 0x140074a90
std::uintptr_t Set_Story_Planets_UF(void* self,std::int32_t index,void* input); // 0x140466ad0
void Refund_Queued_Objects_UF(void* self); // 0x1404986a0
std::uintptr_t Notify_Attached_Object_UF(void* self,void* object,std::uint32_t reason); // 0x1406f3aa0
}
namespace leaf {
void Set_Planet_Row_Visible_UF(std::int32_t row,std::uint8_t visible); // 0x140113050
}
namespace leaf {
std::uint8_t Load_Named_Property_Pairs_UF(void* self,void* input,void* unused,std::uint8_t merge); // 0x1406b76a0
std::uint8_t Append_Named_Tokens_UF(void* self,std::uint32_t kind,const void* input); // 0x1406102b0
void Measure_Wide_Text_Prefix_UF(void* self,const wchar_t* text,void* output,std::int32_t length); // 0x1401f3c20
}
namespace leaf {
void* Insert_Triple_Vector_UF(void* self,void* output,void* position,const void* value); // 0x140553cc0
void* Insert_Wide_Color_UF(void* self,void* position,const void* value); // 0x14009ee00
void Parse_Combobox_UF(void* parser,void* output,void* input); // 0x1401dcd20
}
namespace leaf {
std::uint32_t Count_Script_Types_UF(void* self,void* script,double* result); // 0x14065ebd0
void Play_Tactical_Environment_UF(void* self,std::uint8_t force); // 0x14028ee00
void Clear_Sound_Slots_UF(void* self); // 0x140229c30
}
namespace leaf {
void Parse_Radar_Entry_UF(void* self,const void* key,const void* value,std::uintptr_t context,std::int32_t color,std::int32_t palette); // 0x140356bb0
std::uint32_t Flood_Graph_UF(void* self,const void* initial,std::uint32_t index,void* output,void* bits); // 0x1405a7390
}

namespace leaf {
void* Copy_Internet_Players_UF(const void* self); // 0x14006f420
}

namespace leaf {
std::uint32_t Query_Spatial_Segment_UF(const void* self,const void* query,const float* first,const float* last); // 0x1406b1d00
}

namespace leaf {
void Label_Object_Points_UF(const void* self,std::int32_t id,const char* name); // 0x1401032f0
}

namespace leaf {
void Setup_Tech_Tree_UF(); // 0x14011ebc0
}

namespace leaf {
void Update_Planet_Tooltip_UF(void* self,void* object,void* state,std::int32_t* output); // 0x1403f3830
}
