#pragma once
#include <cstdint>
namespace leaf {
bool Lobby_Has_Conflicting_Values_NX(void* first,void* second,std::int32_t* reason); // 0x1400fddf0
void Resize_State_Vector_NX(void* self,std::int32_t count,std::uint8_t set_count,std::uint8_t copy_old); // 0x1404a9ec0
void* Initialize_Default_Key_Bindings_NX(void* self); // 0x140211940
void Update_Formation_Local_Positions_NX(void* self); // 0x140406510
// Native shared borrowed-member cache, replacing original a28930 and its exit hook.
void* Formation_Member_Cache_NX();
void Destroy_Formation_Member_Cache_NX(); // 0x1407f0ff0
void TacticalCameraControllerClass_Update_Transform_NX(void* self); // 0x1402d0df0
}
