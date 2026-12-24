#pragma once
#include "game/io/dynamic_vector.hpp"
#include <cstddef>
#include <cstdint>
namespace foundation {
struct Name_Reference {char* Name;void* Value;};
static_assert(sizeof(Name_Reference)==0x10);
struct Name_Reference_Vector {
    void* Table;Name_Reference* Entries;std::int32_t Count;std::uint32_t CapacityFlags;
    std::uint8_t PendingClear,Padding[7];
};
static_assert(sizeof(Name_Reference_Vector)==0x20 && offsetof(Name_Reference_Vector,PendingClear)==0x18);
DynamicVectorClass<void*>* Name_Entry_Registry();
DynamicVectorClass<void*>* Name_Vector_Registry();
int Initialize_Name_Entry_Registry();
int Initialize_Name_Vector_Registry();
void Clear_Name_Entry_Registry();
void Clear_Name_Vector_Registry();
void Clear_Name_Reference_Registries();
void Assign_Name_Reference_Text(void* entry,const char* text);
void* Assign_Name_Reference(void* entry,const void* source);
void* Copy_Name_Reference(void* entry,const void* source);
void Destroy_Name_Reference(void* entry);
void* Delete_Name_Reference_Array(void* entry,std::uint32_t flags);
void Clear_Name_Reference_Vector(void* vector);
void Destroy_Name_Reference_Vector(void* vector);
void Unregister_Name_Reference_Vector(void* vector);
void* Construct_Name_Reference_Vector(void* vector,const void* source,bool copy);
void Resize_Name_Reference_Vector(void* vector,std::uint32_t capacity,std::uint8_t activate,std::uint8_t preserve);
void* Assign_Name_Reference_Vector(void* vector,const void* source);
void Append_Name_Reference_Text(void* vector,const char* text);
void Destroy_Name_Reference_Record_Map(void* map);
void Destroy_Name_Reference_Record_Vector(void* vector);
// Record key width is four or eight bytes; the nested registered vector is +8.
void* Construct_Name_Reference_Record(void* record,const void* key,const void* names,bool wide);
void* Copy_Name_Reference_Record_Range(void* first,void* last,void* output,bool wide);
void* Initialize_Name_Reference_Record_Range(void* output,std::uint64_t count,bool wide);
void Adopt_Name_Reference_Record_Storage(void* vector,void* data,std::uint64_t count,std::uint64_t capacity);
void* Insert_Name_Reference_Record(void* vector,void* position,const void* value,bool wide);
void Resize_Name_Reference_Records(void* vector,std::uint64_t count,bool wide);
void Destroy_Name_Entry_Record_Vector(void* vector);
using Name_Lookup=void*(*)(void* context,const char* name);
void Resolve_Name_Reference(void* entry,void* context,Name_Lookup lookup);
void Resolve_Name_Reference_Vector(void* vector,void* context,Name_Lookup lookup);
void Resolve_Name_Reference_Registries(void* context,Name_Lookup lookup);
void Resolve_Primary_Name_Reference(void* entry);
void Resolve_Primary_Name_Reference_Vector(void* vector);
void Resolve_All_Primary_Name_References();
}
