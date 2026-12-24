#pragma once
namespace engine::abilities {
void Install_Enable_Radar_Table(void*) noexcept;
void* New_Enable_Radar();
void* Delete_Enable_Radar(void*,unsigned);
void* Delete_Enable_Radar_Adjusted(void*,unsigned);
const char* Enable_Radar_Name(void*);
bool Enable_Radar_Property(void*,void*,void*,void*);
}
