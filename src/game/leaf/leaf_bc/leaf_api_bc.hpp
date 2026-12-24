#pragma once
namespace leaf {
// Original4220d0; clear linked object entry flags for formation preparation.
void Clear_Entry_Flags_140_BC(void* self);
// Original421fc0; clear path scratch vectors while retaining storage.
void Clear_Two_Vectors_Keep_Capacity_BC(void* self);
// Original419ee0; delegates to the existing native BC owner without changing layout.
void Reset_Sub_Vectors_Set_Mode_3_BC(void* self);
}
