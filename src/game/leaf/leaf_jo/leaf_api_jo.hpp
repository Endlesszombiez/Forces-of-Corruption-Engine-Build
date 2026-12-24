#pragma once

// Node destructors of hash maps, reached through leaf:: entries appended to the owning
// files (each one forwards to the routine at the address in the comment). The first
// argument is the list object, which all four ignore.

namespace leaf {

// 0x14020cb80: affine segment endpoints, delta, squared length, length, unit delta.
float* Transform_Segment_Length_JO(float* output,const float* segment,const float* matrix);

// 0x140248e80: native ordered-bucket range erase for string/list maps.
void* Erase_String_List_Map_Range_JO(void* map,void* first,void* last);

// 0x140144c90 (leaf_iz): frees a 0x38-byte named object node.
void Free_Named_Object_IZ_Entry(void* list, void* node);

// 0x1401bee40 (leaf_hd): destroys a 0x48-byte string vector node.
void Destroy_String_Vector_Node_Entry(void* list, void* node);

// 0x140241b30 (leaf_jb): destroys a 0x40-byte string list object.
void Destroy_String_List_Object_40_Entry(void* list, void* node);

// 0x1404da210 (leaf_ik): destroys a 0x70-byte node.
void Destroy_Node70_Entry(void* list, void* node);

// 0x1403f4db0: unchanged native Rebel/Empire/Neutral lookup sequence.
void Check_Faction_Named_Entries_JO(void* self,void* object);

}  // namespace leaf
