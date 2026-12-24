#pragma once
// Existing native mode-start bodies, exported without image-address adapters.
namespace leaf_ei {void Notify_Mode_Start(void* registry,void* mode);}
namespace leaf {void Set_Target_And_Refresh_Flags_Entry(void* self,void* target);}

namespace leaf_ei {
// 0x1404d9e60: release native player mode state through the existing registry loop.
void Notify_Mode_Stop(void* registry,void* mode);
}
