#pragma once
#include <cstdint>
namespace leaf {
void* Destroy_Selection_SI(void* object,std::uint32_t flags); // 0x1404b42a0
void* Construct_Bounds_SI(void* object,std::int32_t count); // 0x1401a3100
bool Update_State_Label_SI(void* object); // 0x14034b8d0
void Discard_And_Reserve_Names_SI(void* object,std::uint64_t count); // 0x140379110
std::uint64_t Resize_Triples_SI(void* object,std::uint64_t count); // 0x140652cf0
void Resize_Triples_Alternate_SI(void* object,std::uint64_t count); // 0x14050c990
void* Insert_Name_Int_SI(void* object,void* position,const void* source); // 0x1405f8460
void* Concat_Wide_Moving_SI(void* destination,std::uintptr_t unused,void* left,void* right); // 0x1404e57e0
}
namespace leaf {
void* Insert_Text_Record_SI(void* object,void* position,const void* source); // 0x1401fd280
void* Insert_Reference_Int_SI(void* object,void* position,const void* source); // 0x140513810
void* Insert_Named_Record_SI(void* object,void* position,const void* source); // 0x1404c57f0
void* Insert_Name_Qword_SI(void* object,void* position,const void* source); // 0x14032fa80
void Resize_Hash_Array_SI(void* object,std::uint64_t count,const std::uint8_t* value); // 0x140221b60
void* Insert_DrawText_Reference_SI(void* object,void* position,void* const* source); // 0x14001e080
std::int64_t Allocate_Grid_Slot_SI(void* context,void* object,std::uint8_t* grid); // 0x1402def40
}
namespace leaf {
void Parse_Action_SI(void* object,void* cursor); // 0x1405e9910
void Parse_Ability_SI(void* object,void* cursor); // 0x14048d340
bool Parse_Budget_Functions_SI(void* object,void* cursor); // 0x140671d30
bool Any_Ability_Applies_SI(void* object,void* source,void* target); // 0x14052e8d0
float Base_Income_With_Record_SI(void* unused,void* object,void* list); // 0x1403f4940
}
namespace leaf {
void* Pick_Screen_Objects_SI(void* object,float x,float y,void* camera,void(*callback)(void*),void** output); // 0x140266d10
void Show_Station_Scene_SI(void* object,std::int32_t index); // 0x1403c9fc0
}
namespace leaf {
bool Load_Debug_Help_SI(); // 0x14023b670
bool Apply_Scaled_Modifier_SI(void* object,void* source,void* target); // 0x140707b90
bool Update_Player_Visibility_SI(void* object,void* player); // 0x1403fa490
}
namespace leaf {
void Update_Object_Buttons_SI(void* object,void* associations,void* objects); // 0x14031af30
bool Create_Line_SI(void* object,const float* start,const float* end,const char* texture,const void* color,float width,const char* alternate,std::uint32_t flags); // 0x14037eaa0
}
namespace leaf {
void Draw_Terrain_Blend_SI(void* object,const void* record); // 0x1401b9770
}
namespace leaf {void Allocate_Line_Geometry_SI(void* line,std::int64_t count);}
