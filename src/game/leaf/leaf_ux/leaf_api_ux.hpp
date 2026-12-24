#pragma once
#include <cstdint>
namespace leaf {
bool Queue_NAT_Kind_Two_UX(void* self,std::uint16_t kind,void* text); // 0x140223480
std::uint8_t Remove_Matching_Object_Modifiers_UX(void* self,void* object,void* match,std::uintptr_t pass_r9); // 0x140704650
void* Return_Next_Hop_Bool_UX(void* self); // 0x14071fc10
void Relocate_Box_Entry_UX(void* self,void* entry,const void* bounds); // 0x14020f0a0
void Append_Localized_Story_Recap_UX(const char* key,std::uintptr_t argument); // 0x140108590
}
namespace leaf {
bool Initialize_Steam_Connection_UX(void* self); // 0x14006a250
void Print_Goal_List_UX(void* self); // 0x1405868c0
}
namespace leaf {
void Update_Nearby_Object_Values_UX(void* self,void* object,std::uint32_t value); // 0x140719620
}
namespace leaf {
void Print_Budget_Resources_UX(void* self); // 0x140611f20
}
namespace leaf {
bool Insert_Enum_Entry_UX(void* self,std::uint32_t id,const void* name); // 0x1401d9690
}
namespace leaf {
void* Insert_Internet_Player_UX(void* self,void* position,const void* value); // 0x140079610
}
namespace leaf {
bool Parse_AI_Template_Fields_UX(void* self,void* cursor); // 0x1406716f0
}
namespace leaf {
void Register_Planet_Perceptions_UX(void* self); // 0x1404e1910
}
namespace leaf {
void Print_Recent_Plans_UX(void* self); // 0x140587810
}
namespace leaf {
void Refresh_Local_List_UX(); // 0x1400e7b20
void Refresh_English_List_UX(); // 0x1400f85d0
}
namespace leaf {
void Reset_Audio_Language_UX(void* self,std::int32_t language); // 0x140228180
}
namespace leaf {
void Add_Random_Trigger_Prerequisite_UX(void* self,void* object,std::int32_t trigger); // 0x1404bdfa0
}
namespace leaf {
void Parse_Localization_Row_UX(void* self,const wchar_t* input,std::int32_t length,std::int32_t* cursor,void* output); // 0x1401fcb00
void Notify_Target_Arrival_UX(void* self,void* embeddedObject); // 0x140723ac0
}
namespace leaf {
void* Assign_Map_Description_UX(void* self,const void* source); // 0x140478430
}
namespace leaf {
std::uint32_t Find_Nearby_Region_Point_UX(void* self,const float* start,const float* destination,std::int32_t layer,std::int32_t object,std::int32_t radius,float* output); // 0x14050f480
}
namespace leaf {
void Display_LAN_Player_Left_UX(void* player); // 0x1400b2fa0
}
namespace leaf {
void Parse_Map_Header_UX(void* self,void* ownedFilename,void* output); // 0x14047b030
}
namespace leaf {
void Display_Planet_Economy_UX(void* self,std::int32_t index); // 0x140110e40
}
