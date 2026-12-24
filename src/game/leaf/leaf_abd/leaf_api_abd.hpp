#pragma once
#include <cstdint>
namespace leaf {
void Close_Menu_Entry_ABD(void* self); // 0x140027070
void Apply_Galactic_Key_Binding_ABD(std::int32_t phase); // 0x1400ab790
void Apply_Special_Key_Binding_ABD(std::int32_t phase); // 0x1400afb70
std::uint32_t Increment_Conquer_Count_ABD(void* self,void* context); // 0x140454390
std::uintptr_t Auto_Resolve_Callback_ABD(std::int32_t phase); // 0x1400a9840
void Update_Projectile_Hit_ABD(void* self,void* object,const float* position); // 0x1404d0080
void Reset_Mode_Visibility_ABD(void* self); // 0x14028bc80
void Return_To_Main_Menu_ABD(); // 0x140065850
void Load_Selected_Recording_ABD(); // 0x1400c1b60
void Combat_Mode_Dialog_Callback_ABD(void* event); // 0x1400f1070
}namespace leaf {
void Confirm_Space_Key_Binding_ABD(std::int32_t index,const void* key); // 0x1400b0ab0
void Confirm_Land_Key_Binding_ABD(std::int32_t index,const void* key); // 0x1400ac6d0
void Open_Special_Key_Options_ABD(); // 0x1400ae500
}
namespace leaf {
void Change_Planet_Corruption_ABD(void* self,void* planet,std::int32_t old_kind,std::int32_t new_kind,void* owner); // 0x1403f9690
std::uint32_t Update_Surface_Effects_ABD(void* self,void* target,std::uint32_t frame); // 0x140502f70
}
namespace leaf {
void Join_Selected_Lobby_ABD(void* event); // 0x1400b99c0
void Open_Slice_Dialog_ABD(void* self,const void* inputs,std::int32_t kind,float duration,void* callback); // 0x1403c95d0
}
namespace leaf {
void Update_Ballistic_Projectile_ABD(void* self,void* object,std::int32_t frame); // 0x1404ceea0
}
namespace leaf {
bool Resolve_Corruption_Price(void* choice,void* planet_type);
bool Corruption_Requirements_Met(void* choice,void* player);
bool Complete_Corruption_Action_ABD(void* action,std::uint32_t defiler,void* planet); // 0x14052bf50
}
namespace leaf {
bool Set_Capital_Ship_Formation_ABD(void* self,std::int32_t group,std::int32_t count,float* spacing,void* reference); // 0x1404fca30
}
namespace leaf {
std::uint32_t Service_State_Composition_Changed_ABD(void* self); // 0x1405d58f0
}
namespace leaf {
void Service_Pending_Invasion_ABD(void* self); // 0x1402b76a0
}
