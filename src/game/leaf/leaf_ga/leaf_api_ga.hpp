#pragma once
namespace leaf {
// 0x1404d3570: signed key at object+0x11c; borrowed manager count map.
bool Find_Node_Count_Positive_GA(void* self, const void* object);
// 0x14051ffb0: three borrowed 0x28-byte records; float key at +0x24.
void Sort_Three_Records_By_Key24_GA(void* a,void* b,void* c);
// 0x140559b60: borrowed node payload; pointer key is compared at full width.
void* Find_Payload_By_Key_GA(void* self,const void* key);
}
