#pragma once
namespace gameobject {
void Assign_Type_List(void* destination,const void* source);
// Type inheritance uses the existing recovered storage and element owners.
void Assign_Type_Key_Text(void* destination,const void* source);
void Assign_Type_Text_Pairs(void* destination,const void* source);
void Assign_Type_Secondary(void* destination,const void* source);
// Native type assignment: clear old storage, copy source policy, deep-copy raw XYZ bits.
void Assign_Type_Points(void* destination,const void* source);
// Completed releases are nulled so partial cleanup can be retried.
void Release_Type_Secondary_Range(void** first,void** last);
}
