#pragma once
#include <cstdint>
namespace leaf {
void* Copy_Camera_Record_FB(void*,const void*); // 140261590
void Set_Camera_Orthographic_FB(void*,float,float,float,float,float,float); // 140261b50
std::uint32_t Get_Field_C0_If_B8_FB(void*); // 140264780
bool Field_20_Is_One_FB(void*,std::int32_t); // 140264890
void Update_Cursor_Visibility_FB(void*,std::uint8_t); // 140263410
}
