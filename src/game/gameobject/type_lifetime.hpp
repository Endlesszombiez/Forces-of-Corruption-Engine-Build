#pragma once
#include <cstdint>
namespace gameobject {
// Inputs come from the loaded damage/enum services. Enum slot3 supplies PROJECTILE.
// Providers are queried at the original points in initialization, preserving live
// changes made by intervening constructors. Neither result is retained as owned.
struct Type_Default_Inputs {void* Context;const char*(*Read_Damage_Name)(void*);void*(*Read_Surface_Enum)(void*);};
void* Initialize_Type_Defaults(void* self,std::uint32_t id,const Type_Default_Inputs& inputs);
void Install_Type_Table(void* self) noexcept;
void Install_Type_Base_Table(void* self) noexcept;
enum class Type_Vector_Kind {Floats,Hard_Point_Data,Hard_Point_Types};
void Install_Type_Vector_Table(void* vector,Type_Vector_Kind kind) noexcept;
void Destroy_Type_Vector(void* vector,Type_Vector_Kind kind);
void* Construct_Type_Floats(void* self,bool heap,std::int32_t capacity);
void* Construct_Type_Indices(void* self,bool heap,std::int32_t capacity);
void* Construct_Type_Pointers(void* self,bool heap,std::int32_t capacity);
void Destroy_Type_String_Records(void* vector,std::uint32_t stride,std::uint32_t string_offset);
void Destroy_Type_Two_String_Records(void* vector);
void Destroy_Type_Raw_Records(void* vector,std::uint32_t stride);
void Destroy_Type_Byte_Buffer(void* vector);
void Destroy_Type_List(void* list);
void Destroy_Type_Secondary_References(void* vector);
}
