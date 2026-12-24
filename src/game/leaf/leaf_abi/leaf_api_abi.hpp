#pragma once
#include <cstdint>
namespace leaf {
void Update_Cinematic_State_ABI(void* self); // 0x1402cd870
void Update_Galactic_Key_Binding_ABI(void* self); // 0x1400aaf80
void Update_Land_Key_Binding_ABI(void* self); // 0x1400adcc0
void Update_Space_Key_Binding_ABI(void* self); // 0x1400b0a00
}
namespace leaf {
void Mouse_Right_Release_ABI(std::uintptr_t, std::uintptr_t, std::uint32_t packed); // 0x1400639a0
void Mouse_Left_Release_ABI(std::uintptr_t, std::uintptr_t, std::uint32_t packed); // 0x140063880
std::uint8_t Mouse_Double_Click_ABI(std::uintptr_t, std::uintptr_t, std::uint32_t packed); // 0x140063b70
std::uint32_t Mouse_Left_Press_ABI(std::uintptr_t, std::uintptr_t, std::uint32_t packed); // 0x140063700
std::uint8_t Mouse_Wheel_ABI(std::int32_t packed); // 0x140063dd0
}
namespace leaf {
std::uint8_t Try_Hack_Planet_ABI(void*,void* actor,void* planet); // 0x14061b790
std::uint8_t Buy_Planet_Control_ABI(void* actor,void* planet,float cost); // 0x14061b9f0
void Update_Projectile_Range_Position_ABI(void* self,void* object); // 0x1404cec80
}
namespace leaf {
void Handle_Land_Keyboard_Dialog_ABI(void* event); // 0x1400abd60
void Handle_Special_Keyboard_Dialog_ABI(void* event); // 0x1400aeaa0
}
namespace leaf {
void Update_Damaging_Spline_ABI(void* self,void* object); // 0x1404cf460
void Update_Avoiding_Spline_ABI(void* self,void* object); // 0x1404cfc40
}
namespace leaf {
void Handle_Internet_Menu_ABI(void* self,void* event); // 0x140026220
void Handle_Main_Options_ABI(void* event); // 0x1400d35e0
}
namespace leaf {
std::uintptr_t Update_Movement_Groups_ABI(void* self); // 0x1405d51e0
std::uint8_t Apply_Planet_Effect_ABI(void* self,void* actor,void* planet,std::uintptr_t pass_r9); // 0x140707670
}

namespace leaf {
std::uint8_t Try_Slice_ABI(void* self,void* object,void* context,std::uintptr_t pass_r9); // 0x1406187a0
}

namespace leaf {
void Quick_Save_ABI(void* self); // 0x140055c00
}

namespace leaf {
std::uint32_t Update_Tactical_Superweapon_ABI(void* self,void* input,std::uint32_t frame); // 0x14042a7b0
}
