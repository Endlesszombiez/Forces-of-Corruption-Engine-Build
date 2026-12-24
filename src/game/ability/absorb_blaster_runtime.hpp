#pragma once
namespace engine::abilities {
void Install_Absorb_Blaster_Table(void*) noexcept;
void* New_Absorb_Blaster();
void* Delete_Absorb_Blaster(void*,unsigned flags);
void* Delete_Absorb_Blaster_Adjusted(void*,unsigned flags);
}
