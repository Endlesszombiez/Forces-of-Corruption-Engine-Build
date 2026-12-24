#pragma once
#include <cstddef>
#include <cstdint>
namespace engine::graphics {
struct Draw_Primitive {
 void** Vtable;float Color[4];std::int32_t Blend;
 float X,Y,Width,Height,Opacity;std::uint8_t Rectangle,Padding31[7];void* Owner;
};
static_assert(sizeof(Draw_Primitive)==0x40 && offsetof(Draw_Primitive,Owner)==0x38);
static_assert(offsetof(Draw_Primitive,Blend)==0x18 && offsetof(Draw_Primitive,Rectangle)==0x30);
void* Construct_Draw_Primitive(void*);
void* Construct_Draw_Primitive_Rect(void*,float,float,float,float);
void* Copy_Draw_Primitive(void*,const void*);
void* Assign_Draw_Primitive(void*,const void*);
bool Destroy_Draw_Primitive(void*);
void* Delete_Draw_Primitive(void*,std::uint32_t);
void Set_Draw_Position(void*,float,float);
void Offset_Draw_Position(void*,float,float);
void Set_Draw_Extent(void*,float,float);
void Set_Draw_Color(void*,const void*);
bool Draw_Primitive_Has_Color(void*);
}
