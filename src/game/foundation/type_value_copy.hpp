#pragma once
namespace leaf {
// Existing recovered copy implementations, shared by type inheritance.
void* Copy_Named_Int_Entries_BA(void* first,void* last,void* destination);
void* Assign_Dword_Vector_FX(void* destination,const void* source);
void* Assign_Named_Entry_EY(void* destination,const void* source);
}
