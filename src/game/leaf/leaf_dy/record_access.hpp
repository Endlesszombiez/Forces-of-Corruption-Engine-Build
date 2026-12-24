#pragma once
namespace leaf_dy {
void* Construct_Dword_Key_And_Vector(void*,const void*,const void*);
void* Construct_Qword_Key_And_Vector(void*,const void*,const void*);
void* Construct_NameRef_And_Text(void* self,const void* name,const void* text);
}

namespace leaf_dy {void Release_Owned_Records_And_Clear(void*);}
